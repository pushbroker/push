package push.messages

import kotlinx.serialization.Serializable
import push.messages.serialization.NotificationMessageSerializer
import push.types.ApplicationName
import push.types.InstanceName
import push.types.NotificationId
import push.types.ProjectName

@Serializable(NotificationMessageSerializer::class)
sealed class NotificationMessage(
    val id: NotificationId,
    val scope: Scope,
    val content: String,
) {
    data class Scope(
        val project: ProjectName,
        val application: ApplicationName,
        val instance: InstanceName?,
    )
}