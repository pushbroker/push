package push.messages.gateway.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.gateway.CreateSessionRequest
import push.messages.serialization.MappingSerializer

class CreateSessionRequestSerializer :
    MappingSerializer<CreateSessionRequest, push.messages.gateway.schema.CreateSessionRequest> {
    override val serializer: KSerializer<push.messages.gateway.schema.CreateSessionRequest>
        get() = push.messages.gateway.schema.CreateSessionRequest.serializer()

    override fun fromSerializable(value: push.messages.gateway.schema.CreateSessionRequest): CreateSessionRequest =
        CreateSessionRequest(
            Convert.publicKey.from(value.publicKey),
        )

    override fun toSerializable(value: CreateSessionRequest): push.messages.gateway.schema.CreateSessionRequest =
        push.messages.gateway.schema.CreateSessionRequest(
            Convert.publicKey.to(value.publicKey),
        )
}