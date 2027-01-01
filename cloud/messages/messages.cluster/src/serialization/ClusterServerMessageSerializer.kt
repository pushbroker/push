package push.messages.cluster.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.cluster.ClusterServerCreateSessionLinkResponse
import push.messages.cluster.ClusterServerMessage
import push.messages.cluster.ClusterServerSessionLinkMessage
import push.messages.serialization.MappingSerializer

class ClusterServerMessageSerializer :
    MappingSerializer<ClusterServerMessage, push.messages.cluster.schema.ClusterServerMessage> {
    override val serializer: KSerializer<push.messages.cluster.schema.ClusterServerMessage>
        get() = push.messages.cluster.schema.ClusterServerMessage.serializer()

    override fun fromSerializable(
        value: push.messages.cluster.schema.ClusterServerMessage,
    ): ClusterServerMessage =
        when (val response = Convert.from(value.message)) {
            is push.messages.cluster.schema.ClusterServerMessage.OneOfMessage.SessionLinkMessage ->
                with(response.sessionLinkMessage) {
                    ClusterServerSessionLinkMessage(
                        track = Convert.track.from(value.track),
                        sessionLinkId = Convert.sessionLinkId.from(sessionLinkId),
                        cryptogram = Convert.cryptogram.from(cryptogram),
                    )
                }

            is push.messages.cluster.schema.ClusterServerMessage.OneOfMessage.CreateSessionLinkResponse ->
                ClusterServerCreateSessionLinkResponse(
                    track = Convert.track.from(value.track),
                    requestId = Convert.uuid.from(response.createSessionLinkResponse.requestId),
                    result = when (val result = Convert.from(response.createSessionLinkResponse.result)) {
                        is push.messages.cluster.schema.ClusterServerMessage.CreateSessionLinkResponse.OneOfResult.Success ->
                            ClusterServerCreateSessionLinkResponse.Success(
                                sessionLinkId = Convert.sessionLinkId.from(result.success.sessionLinkId),
                                cryptogram = Convert.cryptogram.from(result.success.cryptogram),
                            )

                        is push.messages.cluster.schema.ClusterServerMessage.CreateSessionLinkResponse.OneOfResult.Error ->
                            ClusterServerCreateSessionLinkResponse.Error(
                                cryptogram = Convert.cryptogram.from(result.error.cryptogram),
                            )
                    },
                )
        }

    override fun toSerializable(
        value: ClusterServerMessage,
    ): push.messages.cluster.schema.ClusterServerMessage =
        push.messages.cluster.schema.ClusterServerMessage(
            track = Convert.track.to(value.track),
            message = when (value) {
                is ClusterServerSessionLinkMessage ->
                    push.messages.cluster.schema.ClusterServerMessage.OneOfMessage.SessionLinkMessage(
                        push.messages.cluster.schema.SessionLinkMessage(
                            sessionLinkId = Convert.sessionLinkId.to(value.sessionLinkId),
                            cryptogram = Convert.cryptogram.to(value.cryptogram),
                        ),
                    )

                is ClusterServerCreateSessionLinkResponse ->
                    push.messages.cluster.schema.ClusterServerMessage.OneOfMessage.CreateSessionLinkResponse(
                        push.messages.cluster.schema.ClusterServerMessage.CreateSessionLinkResponse(
                            requestId = Convert.uuid.to(value.requestId),
                            result =
                                when (value.result) {
                                    is ClusterServerCreateSessionLinkResponse.Success ->
                                        push.messages.cluster.schema.ClusterServerMessage.CreateSessionLinkResponse.OneOfResult.Success(
                                            success = push.messages.cluster.schema.ClusterServerMessage.CreateSessionLinkResponse.Success(
                                                sessionLinkId = Convert.sessionLinkId.to(value.result.sessionLinkId),
                                                cryptogram = Convert.cryptogram.to(value.result.cryptogram),
                                            ),
                                        )

                                    is ClusterServerCreateSessionLinkResponse.Error ->
                                        push.messages.cluster.schema.ClusterServerMessage.CreateSessionLinkResponse.OneOfResult.Error(
                                            error = push.messages.cluster.schema.ClusterServerMessage.CreateSessionLinkResponse.Error(
                                                cryptogram = Convert.cryptogram.to(value.result.cryptogram),
                                            ),
                                        )
                                },
                        ),
                    )
            },
        )
}