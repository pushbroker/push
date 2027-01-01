package push.messages.gateway.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.gateway.CreateSessionLinkResponse
import push.messages.serialization.MappingSerializer

class CreateSessionLinkResponseSerializer :
    MappingSerializer<CreateSessionLinkResponse, push.messages.gateway.schema.CreateSessionLinkResponse> {
    override val serializer: KSerializer<push.messages.gateway.schema.CreateSessionLinkResponse>
        get() = push.messages.gateway.schema.CreateSessionLinkResponse.serializer()

    override fun fromSerializable(
        value: push.messages.gateway.schema.CreateSessionLinkResponse,
    ): CreateSessionLinkResponse =
        CreateSessionLinkResponse(
            sessionLinkId = Convert.sessionLinkId.from(value.sessionLinkId),
            sessionPublicKey = Convert.publicKey.from(value.sessionPublicKey),
            apiToken = Convert.apiToken.from(value.apiToken),
        )

    override fun toSerializable(
        value: CreateSessionLinkResponse,
    ): push.messages.gateway.schema.CreateSessionLinkResponse =
        push.messages.gateway.schema.CreateSessionLinkResponse(
            sessionLinkId = Convert.sessionLinkId.to(value.sessionLinkId),
            sessionPublicKey = Convert.publicKey.to(value.sessionPublicKey),
            apiToken = Convert.apiToken.to(value.apiToken),
        )
}