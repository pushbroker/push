package push.gateway.data

import org.jetbrains.exposed.v1.r2dbc.insert
import org.jetbrains.exposed.v1.r2dbc.insertAndGetId
import push.gateway.data.schema.NotificationsTable
import push.gateway.data.schema.ToastNotificationsTable
import push.types.*

class NotificationsRepository {
    suspend fun insert(
        projectId: ProjectId,
        applicationName: ApplicationName,
        sessionId: SessionId?,
        instance: InstanceName?,
        content: String,
    ): NotificationId =
        NotificationId(
            NotificationsTable.insertAndGetId {
                it[NotificationsTable.applicationId] = ApplicationsRepository.selectId(projectId, applicationName)
                it[NotificationsTable.sessionId] = sessionId?.value
                it[NotificationsTable.instance] = instance?.value
                it[NotificationsTable.content] = content
            }.value,
        )

    suspend fun insertToast(
        notificationId: NotificationId,
        title: String,
        body: String,
    ) {
        ToastNotificationsTable.insert {
            it[ToastNotificationsTable.notificationId] = notificationId.value
            it[ToastNotificationsTable.title] = title
            it[ToastNotificationsTable.body] = body
        }
    }
}