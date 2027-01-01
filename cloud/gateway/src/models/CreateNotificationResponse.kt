package push.gateway.models

import kotlinx.serialization.Serializable
import push.types.NotificationId

@Serializable
data class CreateNotificationResponse(
    val id: NotificationId,
)