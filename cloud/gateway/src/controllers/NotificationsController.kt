package push.gateway.controllers

import io.ktor.http.*
import org.jetbrains.exposed.v1.r2dbc.R2dbcDatabase
import org.jetbrains.exposed.v1.r2dbc.transactions.suspendTransaction
import org.slf4j.Logger
import push.Bounds
import push.gateway.data.ClustersRepository
import push.gateway.data.NotificationsRepository
import push.gateway.models.CreateNotificationRequest
import push.gateway.models.CreateNotificationResponse
import push.gateway.principals.JwtPrincipal
import push.infrastructure.LoggerMdc
import push.ktor.HttpStatusException
import push.messages.DataNotificationMessage
import push.messages.NotificationMessage
import push.messages.ToastNotificationMessage
import push.messages.mq.MqNotificationMessage
import push.mq.MqPublisher
import push.types.NotificationId
import push.types.SessionId

internal class NotificationsController(
    private val notificationsRepository: NotificationsRepository,
    private val clustersRepository: ClustersRepository,
    private val database: R2dbcDatabase,
) {
    context(logger: Logger)
    suspend fun create(
        jwtPrincipal: JwtPrincipal,
        request: CreateNotificationRequest,
        mqPublisher: MqPublisher,
    ): CreateNotificationResponse =
        LoggerMdc.contextParameters(
            {
                setProject(jwtPrincipal.projectName)
                setApplication(request.scope.application)
            },
        ) {
            with(request.scope) {
                if (session == null && instance != null)
                    throw HttpStatusException(HttpStatusCode.BadRequest)
            }
            if (request.content.length !in Bounds.Notification.CONTENT_LENGTH)
                throw HttpStatusException(HttpStatusCode.BadRequest)
            request.toast?.let { toast: CreateNotificationRequest.Toast ->
                if (toast.title.length !in Bounds.Notification.Toast.TITLE_LENGTH)
                    throw HttpStatusException(HttpStatusCode.BadRequest)
                if (toast.body.length > Bounds.Notification.Toast.BODY_MAX_LENGTH)
                    throw HttpStatusException(HttpStatusCode.BadRequest)
            }
            val notificationId: NotificationId =
                saveNotification(jwtPrincipal, request)
            LoggerMdc.contextParameters(
                {
                    setNotification(notificationId)
                },
            ) {
                logger.info("Notification created")
                sendMqNotification(jwtPrincipal, request, notificationId, mqPublisher)
                logger.info("Notification sent")
            }
            CreateNotificationResponse(notificationId)
        }

    private suspend fun saveNotification(
        jwtPrincipal: JwtPrincipal,
        request: CreateNotificationRequest,
    ): NotificationId =
        suspendTransaction(database) {
            val notificationId: NotificationId =
                notificationsRepository.insert(
                    projectId = jwtPrincipal.projectId,
                    applicationName = request.scope.application,
                    sessionId = request.scope.session,
                    instance = request.scope.instance,
                    content = request.content,
                )
            request.toast?.let { toast: CreateNotificationRequest.Toast ->
                notificationsRepository.insertToast(
                    notificationId = notificationId,
                    title = toast.title,
                    body = toast.body,
                )
            }
            notificationId
        }

    private suspend fun sendMqNotification(
        jwtPrincipal: JwtPrincipal,
        request: CreateNotificationRequest,
        notificationId: NotificationId,
        mqPublisher: MqPublisher,
    ) {
        val mqNotificationMessage: MqNotificationMessage =
            createMqNotificationMessage(jwtPrincipal, request, notificationId)
        val sessionId: SessionId? = mqNotificationMessage.sessionId
        if (sessionId == null) {
            mqPublisher.publish(mqNotificationMessage, subscription = null)
        } else {
            clustersRepository.getMqSubscriptionsBySessionId(sessionId)
                .collect { subscription: String ->
                    mqPublisher.publish(mqNotificationMessage, subscription)
                }
        }
    }

    private fun createMqNotificationMessage(
        jwtPrincipal: JwtPrincipal,
        request: CreateNotificationRequest,
        notificationId: NotificationId,
    ): MqNotificationMessage {
        val scope = NotificationMessage.Scope(
            project = jwtPrincipal.projectName,
            application = request.scope.application,
            instance = request.scope.instance,
        )
        val notification: NotificationMessage =
            if (request.toast == null)
                DataNotificationMessage(
                    id = notificationId,
                    scope = scope,
                    content = request.content,
                )
            else
                ToastNotificationMessage(
                    id = notificationId,
                    scope = scope,
                    content = request.content,
                    title = request.toast.title,
                    body = request.toast.body,
                )
        return MqNotificationMessage(
            sessionId = request.scope.session,
            notification = notification,
        )
    }
}