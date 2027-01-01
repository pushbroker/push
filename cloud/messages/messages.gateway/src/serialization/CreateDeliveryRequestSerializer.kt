package push.messages.gateway.serialization

import kotlinx.serialization.KSerializer
import kotlinx.serialization.SerializationException
import push.messages.Convert
import push.messages.gateway.CreateDeliveryRequest
import push.messages.gateway.CreateDeliveryRequest.DeliveryStatus
import push.messages.serialization.MappingSerializer

class CreateDeliveryRequestSerializer :
    MappingSerializer<CreateDeliveryRequest, push.messages.gateway.schema.CreateDeliveryRequest> {
    override val serializer: KSerializer<push.messages.gateway.schema.CreateDeliveryRequest>
        get() = push.messages.gateway.schema.CreateDeliveryRequest.serializer()

    override fun fromSerializable(value: push.messages.gateway.schema.CreateDeliveryRequest): CreateDeliveryRequest =
        CreateDeliveryRequest(
            Convert.notificationId.from(value.notificationId),
            when (value.status) {
                push.messages.gateway.schema.CreateDeliveryRequest.DeliveryStatus.ERROR -> DeliveryStatus.Error
                push.messages.gateway.schema.CreateDeliveryRequest.DeliveryStatus.SUCCESS -> DeliveryStatus.Success
                push.messages.gateway.schema.CreateDeliveryRequest.DeliveryStatus.UNSPECIFIED ->
                    throw SerializationException("Delivery status unspecified")
            },
        )

    override fun toSerializable(value: CreateDeliveryRequest): push.messages.gateway.schema.CreateDeliveryRequest =
        push.messages.gateway.schema.CreateDeliveryRequest(
            Convert.notificationId.to(value.notificationId),
            when (value.status) {
                DeliveryStatus.Error -> push.messages.gateway.schema.CreateDeliveryRequest.DeliveryStatus.ERROR
                DeliveryStatus.Success -> push.messages.gateway.schema.CreateDeliveryRequest.DeliveryStatus.SUCCESS
            },
        )
}