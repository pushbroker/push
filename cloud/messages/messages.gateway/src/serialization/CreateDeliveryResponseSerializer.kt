package push.messages.gateway.serialization

import kotlinx.serialization.KSerializer
import push.messages.gateway.CreateDeliveryResponse
import push.messages.serialization.MappingSerializer

class CreateDeliveryResponseSerializer :
    MappingSerializer<CreateDeliveryResponse, push.messages.gateway.schema.CreateDeliveryResponse> {
    override val serializer: KSerializer<push.messages.gateway.schema.CreateDeliveryResponse>
        get() = push.messages.gateway.schema.CreateDeliveryResponse.serializer()

    override fun fromSerializable(value: push.messages.gateway.schema.CreateDeliveryResponse): CreateDeliveryResponse =
        CreateDeliveryResponse()

    override fun toSerializable(value: CreateDeliveryResponse): push.messages.gateway.schema.CreateDeliveryResponse =
        push.messages.gateway.schema.CreateDeliveryResponse()
}