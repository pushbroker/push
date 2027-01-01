package push.messages.gateway.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.gateway.CreateSessionLinkRequest
import push.messages.serialization.MappingSerializer

class CreateSessionLinkRequestSerializer :
    MappingSerializer<CreateSessionLinkRequest, push.messages.gateway.schema.CreateSessionLinkRequest> {
    override val serializer: KSerializer<push.messages.gateway.schema.CreateSessionLinkRequest>
        get() = push.messages.gateway.schema.CreateSessionLinkRequest.serializer()

    override fun fromSerializable(
        value: push.messages.gateway.schema.CreateSessionLinkRequest,
    ): CreateSessionLinkRequest =
        CreateSessionLinkRequest(
            sessionId = Convert.sessionId.from(value.sessionId),
            version = Convert.string.from(value.version),
        )

    override fun toSerializable(
        value: CreateSessionLinkRequest,
    ): push.messages.gateway.schema.CreateSessionLinkRequest =
        push.messages.gateway.schema.CreateSessionLinkRequest(
            sessionId = Convert.sessionId.to(value.sessionId),
            version = Convert.string.to(value.version),
        )
}