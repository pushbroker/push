package push.messages.cluster.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.cluster.ClusterClientCreateSessionLinkRequest
import push.messages.cluster.ClusterClientMessage
import push.messages.cluster.ClusterClientRemoveSessionLinkRequest
import push.messages.cluster.ClusterClientSessionLinkMessage
import push.messages.serialization.MappingSerializer

class ClusterClientMessageSerializer :
    MappingSerializer<ClusterClientMessage, push.messages.cluster.schema.ClusterClientMessage> {
    override val serializer: KSerializer<push.messages.cluster.schema.ClusterClientMessage>
        get() = push.messages.cluster.schema.ClusterClientMessage.serializer()

    override fun fromSerializable(value: push.messages.cluster.schema.ClusterClientMessage): ClusterClientMessage =
        when (val message = Convert.from(value.message)) {
            is push.messages.cluster.schema.ClusterClientMessage.OneOfMessage.SessionLinkMessage ->
                with(message.sessionLinkMessage) {
                    ClusterClientSessionLinkMessage(
                        track = Convert.track.from(value.track),
                        sessionLinkId = Convert.sessionLinkId.from(sessionLinkId),
                        cryptogram = Convert.cryptogram.from(cryptogram),
                    )
                }

            is push.messages.cluster.schema.ClusterClientMessage.OneOfMessage.CreateSessionLinkRequest ->
                with(message.createSessionLinkRequest) {
                    ClusterClientCreateSessionLinkRequest(
                        track = Convert.track.from(value.track),
                        requestId = Convert.uuid.from(requestId),
                        ephemeralKey = Convert.publicKey.from(ephemeralKey),
                        cryptogram = Convert.cryptogram.from(cryptogram),
                    )
                }

            is push.messages.cluster.schema.ClusterClientMessage.OneOfMessage.RemoveSessionLinkRequest ->
                ClusterClientRemoveSessionLinkRequest(
                    track = Convert.track.from(value.track),
                    sessionLinkId = Convert.sessionLinkId.from(message.removeSessionLinkRequest.sessionLinkId),
                )
        }

    override fun toSerializable(value: ClusterClientMessage): push.messages.cluster.schema.ClusterClientMessage =
        push.messages.cluster.schema.ClusterClientMessage(
            track = Convert.track.to(value.track),
            message = when (value) {
                is ClusterClientSessionLinkMessage ->
                    push.messages.cluster.schema.ClusterClientMessage.OneOfMessage.SessionLinkMessage(
                        push.messages.cluster.schema.SessionLinkMessage(
                            sessionLinkId = Convert.sessionLinkId.to(value.sessionLinkId),
                            cryptogram = Convert.cryptogram.to(value.cryptogram),
                        ),
                    )

                is ClusterClientCreateSessionLinkRequest ->
                    push.messages.cluster.schema.ClusterClientMessage.OneOfMessage.CreateSessionLinkRequest(
                        push.messages.cluster.schema.ClusterClientMessage.CreateSessionLinkRequest(
                            requestId = Convert.uuid.to(value.requestId),
                            ephemeralKey = Convert.publicKey.to(value.ephemeralKey),
                            cryptogram = Convert.cryptogram.to(value.cryptogram),
                        ),
                    )

                is ClusterClientRemoveSessionLinkRequest ->
                    push.messages.cluster.schema.ClusterClientMessage.OneOfMessage.RemoveSessionLinkRequest(
                        push.messages.cluster.schema.ClusterClientMessage.RemoveSessionLinkRequest(
                            sessionLinkId = Convert.sessionLinkId.to(value.sessionLinkId),
                        ),
                    )
            },
        )
}