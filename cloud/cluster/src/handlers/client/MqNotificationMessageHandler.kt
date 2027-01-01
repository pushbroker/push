package push.cluster.handlers.client

import kotlinx.serialization.protobuf.ProtoBuf
import org.slf4j.Logger
import push.cluster.SessionLink
import push.cluster.handlers.Handler
import push.crypto.aes.Aes256
import push.infrastructure.LoggerMdc
import push.messages.Cryptogram
import push.messages.cluster.ClusterServerMessage
import push.messages.cluster.ClusterServerSessionLinkMessage
import push.messages.mq.MqNotificationMessage
import push.messages.session.SessionServerNotificationMessage
import push.messages.session.serialization.SessionServerMessageSerializer
import push.types.SessionLinkId
import push.types.Track

internal class MqNotificationMessageHandler(
    private val sessions: Map<SessionLinkId, SessionLink>,
    private val sendMessage: suspend (ClusterServerMessage) -> Unit,
) : Handler<MqNotificationMessage> {
    context(logger: Logger)
    override suspend fun handle(input: MqNotificationMessage) {
        val sessionsSource: Map<SessionLinkId, SessionLink> =
            if (input.sessionId == null)
                sessions
            else
                sessions.filter {
                    it.value.sessionId == input.sessionId
                }
        val recipients: Map<SessionLinkId, SessionLink> =
            sessionsSource
                .filterValues { sessionLink: SessionLink ->
                    with(input.notification.scope) {
                        sessionLink.applications[project]
                            ?.contains(application)
                            ?: false
                    }
                }
        if (recipients.isEmpty())
            return

        val notificationMessage: ByteArray =
            ProtoBuf.encodeToByteArray(
                serializer = SessionServerMessageSerializer(),
                value = SessionServerNotificationMessage(input.notification),
            )
        LoggerMdc.contextParameters(
            {
                with(input.notification) {
                    setProject(scope.project)
                    setApplication(scope.application)
                    setNotification(id)
                }
            },
        ) {
            for ((sessionLinkId: SessionLinkId, sessionLink: SessionLink) in recipients) {
                val track: Track = Track.generate()
                LoggerMdc.contextParameters(
                    {
                        setTrack(track)
                        setSession(sessionLink.sessionId)
                    },
                ) {
                    logger.info("Forwarding notification")
                    val cryptogram: Cryptogram =
                        Aes256(sessionLink.key)
                            .encrypt(notificationMessage)
                    sendMessage(
                        ClusterServerSessionLinkMessage(track, sessionLinkId, cryptogram),
                    )
                }
            }
        }
    }
}