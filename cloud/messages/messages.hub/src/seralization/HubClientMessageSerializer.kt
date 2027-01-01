package push.messages.hub.seralization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.hub.HubClientCreateSessionLinkRequest
import push.messages.hub.HubClientMessage
import push.messages.hub.HubClientSessionLinkMessage
import push.messages.serialization.MappingSerializer

class HubClientMessageSerializer :
    MappingSerializer<HubClientMessage, push.messages.hub.schema.HubClientMessage> {
    override val serializer: KSerializer<push.messages.hub.schema.HubClientMessage>
        get() = push.messages.hub.schema.HubClientMessage.serializer()

    override fun fromSerializable(
        value: push.messages.hub.schema.HubClientMessage,
    ): HubClientMessage =
        when (val message = Convert.from(value.message)) {
            is push.messages.hub.schema.HubClientMessage.OneOfMessage.SessionLinkMessage ->
                HubClientSessionLinkMessage(
                    track = Convert.track.from(value.track),
                    cryptogram = Convert.cryptogram.from(message.sessionLinkMessage.cryptogram),
                )

            is push.messages.hub.schema.HubClientMessage.OneOfMessage.CreateSessionLinkRequest ->
                HubClientCreateSessionLinkRequest(
                    track = Convert.track.from(value.track),
                    ephemeralKey = Convert.publicKey.from(message.createSessionLinkRequest.ephemeralKey),
                    cryptogram = Convert.cryptogram.from(message.createSessionLinkRequest.cryptogram),
                )
        }

    override fun toSerializable(
        value: HubClientMessage,
    ): push.messages.hub.schema.HubClientMessage =
        push.messages.hub.schema.HubClientMessage(
            track = Convert.track.to(value.track),
            message = when (value) {
                is HubClientSessionLinkMessage ->
                    push.messages.hub.schema.HubClientMessage.OneOfMessage.SessionLinkMessage(
                        push.messages.hub.schema.SessionLinkMessage(
                            cryptogram = Convert.cryptogram.to(value.cryptogram),
                        ),
                    )

                is HubClientCreateSessionLinkRequest ->
                    push.messages.hub.schema.HubClientMessage.OneOfMessage.CreateSessionLinkRequest(
                        push.messages.hub.schema.HubClientMessage.CreateSessionLinkRequest(
                            ephemeralKey = Convert.publicKey.to(value.ephemeralKey),
                            cryptogram = Convert.cryptogram.to(value.cryptogram),
                        ),
                    )
            },
        )
}