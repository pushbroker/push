package push.messages.gateway

import kotlinx.serialization.Serializable
import push.messages.gateway.serialization.CreateDeliveryRequestSerializer
import push.types.NotificationId

@Serializable(CreateDeliveryRequestSerializer::class)
class CreateDeliveryRequest(
    val notificationId: NotificationId,
    val status: DeliveryStatus,
) {
    enum class DeliveryStatus(val value: UByte) {
        Error(0u),
        Success(1u),
    }
}