package push.messages.gateway.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.gateway.CreateSessionResponse
import push.messages.serialization.MappingSerializer

class CreateSessionResponseSerializer :
    MappingSerializer<CreateSessionResponse, push.messages.gateway.schema.CreateSessionResponse> {
    override val serializer: KSerializer<push.messages.gateway.schema.CreateSessionResponse>
        get() = push.messages.gateway.schema.CreateSessionResponse.serializer()

    override fun fromSerializable(value: push.messages.gateway.schema.CreateSessionResponse): CreateSessionResponse =
        CreateSessionResponse(
            Convert.sessionId.from(value.sessionId),
        )

    override fun toSerializable(value: CreateSessionResponse): push.messages.gateway.schema.CreateSessionResponse =
        push.messages.gateway.schema.CreateSessionResponse(
            Convert.sessionId.to(value.sessionId),
        )
}