package push.messages.hub.seralization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.hub.HubServerCreateSessionLinkResponse
import push.messages.hub.HubServerMessage
import push.messages.hub.HubServerSessionLinkMessage
import push.messages.serialization.MappingSerializer

class HubServerMessageSerializer :
    MappingSerializer<HubServerMessage, push.messages.hub.schema.HubServerMessage> {
    override val serializer: KSerializer<push.messages.hub.schema.HubServerMessage>
        get() = push.messages.hub.schema.HubServerMessage.serializer()

    override fun fromSerializable(
        value: push.messages.hub.schema.HubServerMessage,
    ): HubServerMessage =
        when (val message = Convert.from(value.message)) {
            is push.messages.hub.schema.HubServerMessage.OneOfMessage.SessionLinkMessage ->
                HubServerSessionLinkMessage(
                    track = Convert.track.from(value.track),
                    cryptogram = Convert.cryptogram.from(message.sessionLinkMessage.cryptogram),
                )

            is push.messages.hub.schema.HubServerMessage.OneOfMessage.CreateSessionLinkResponse ->
                HubServerCreateSessionLinkResponse(
                    track = Convert.track.from(value.track),
                    cryptogram = Convert.cryptogram.from(message.createSessionLinkResponse.cryptogram),
                )
        }

    override fun toSerializable(
        value: HubServerMessage,
    ): push.messages.hub.schema.HubServerMessage =
        push.messages.hub.schema.HubServerMessage(
            track = Convert.track.to(value.track),
            message = when (value) {
                is HubServerSessionLinkMessage ->
                    push.messages.hub.schema.HubServerMessage.OneOfMessage.SessionLinkMessage(
                        push.messages.hub.schema.SessionLinkMessage(
                            cryptogram = Convert.cryptogram.to(value.cryptogram),
                        ),
                    )

                is HubServerCreateSessionLinkResponse ->
                    push.messages.hub.schema.HubServerMessage.OneOfMessage.CreateSessionLinkResponse(
                        push.messages.hub.schema.HubServerMessage.CreateSessionLinkResponse(
                            cryptogram = Convert.cryptogram.to(value.cryptogram),
                        ),
                    )
            },
        )
}