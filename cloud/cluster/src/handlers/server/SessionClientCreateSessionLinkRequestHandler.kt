package push.cluster.handlers.server

import io.ktor.http.*
import kotlinx.coroutines.CancellationException
import kotlinx.serialization.protobuf.ProtoBuf
import org.slf4j.Logger
import push.cluster.AppConfig
import push.cluster.GatewayApiClient
import push.cluster.SessionLink
import push.cluster.handlers.Handler
import push.crypto.KeyAgreement
import push.crypto.aes.Aes256
import push.crypto.aes.Aes256Key
import push.crypto.x25519.X25519PublicKey
import push.ktor.HttpStatusException
import push.messages.Cryptogram
import push.messages.cluster.ClusterClientCreateSessionLinkRequest
import push.messages.cluster.ClusterServerCreateSessionLinkResponse
import push.messages.cluster.ClusterServerMessage
import push.messages.gateway.CreateSessionLinkRequest
import push.messages.gateway.CreateSessionLinkResponse
import push.messages.session.SessionClientCreateSessionLinkRequest
import push.messages.session.SessionServerCreateSessionLinkResponse
import push.messages.session.serialization.SessionClientCreateSessionLinkRequestSerializer
import push.messages.session.serialization.SessionServerCreateSessionLinkResponseSerializer
import push.types.PublicKey
import push.types.SessionLinkId

internal class SessionClientCreateSessionLinkRequestHandler(
    private val keyAgreement: KeyAgreement,
    private val sessions: MutableMap<SessionLinkId, SessionLink>,
    private val appConfig: AppConfig,
    private val sendMessage: suspend (ClusterServerMessage) -> Unit,
) : Handler<ClusterClientCreateSessionLinkRequest> {
    companion {
        private fun calculateKey(
            keyAgreement: KeyAgreement,
            peerKey: PublicKey,
        ): Aes256Key =
            Aes256Key(
                keyAgreement.calculate(
                    X25519PublicKey(peerKey.value),
                ),
            )
    }

    context(logger: Logger)
    override suspend fun handle(input: ClusterClientCreateSessionLinkRequest) {
        val ephemeralCipher = Aes256(
            key = calculateKey(keyAgreement, input.ephemeralKey),
        )
        val createSessionLinkRequest: SessionClientCreateSessionLinkRequest =
            ProtoBuf.decodeFromByteArray(
                deserializer = SessionClientCreateSessionLinkRequestSerializer(),
                bytes = ephemeralCipher.decrypt(input.cryptogram),
            )
        val result: ClusterServerCreateSessionLinkResponse.Result =
            try {
                handle(ephemeralCipher, createSessionLinkRequest)
            } catch (cause: CancellationException) {
                throw cause
            } catch (cause: Throwable) {
                logger.error("Unexpected exception while creating session link", cause)
                ClusterServerCreateSessionLinkResponse.Error(
                    cryptogram = createCryptogram(
                        cipher = ephemeralCipher,
                        response = SessionServerCreateSessionLinkResponse.Error(
                            code = SessionServerCreateSessionLinkResponse.Error.Code.Unspecified,
                        ),
                    ),
                )
            }
        sendMessage(
            ClusterServerCreateSessionLinkResponse(
                track = input.track,
                requestId = input.requestId,
                result = result,
            ),
        )
    }

    private suspend fun handle(
        ephemeralCipher: Aes256,
        createSessionLinkRequest: SessionClientCreateSessionLinkRequest,
    ): ClusterServerCreateSessionLinkResponse.Result {
        val gatewayResponse: CreateSessionLinkResponse =
            try {
                GatewayApiClient(appConfig.gateway)
                    .use { apiClient: GatewayApiClient ->
                        apiClient.createClusterSessionLink(
                            CreateSessionLinkRequest(
                                createSessionLinkRequest.sessionId,
                                createSessionLinkRequest.version,
                            ),
                        )
                    }
            } catch (cause: HttpStatusException) {
                val errorCode: SessionServerCreateSessionLinkResponse.Error.Code =
                    if (cause.statusCode == HttpStatusCode.NotFound) {
                        SessionServerCreateSessionLinkResponse.Error.Code.InvalidSession
                    } else {
                        throw cause
                    }
                return ClusterServerCreateSessionLinkResponse.Error(
                    cryptogram = createCryptogram(
                        cipher = ephemeralCipher,
                        response = SessionServerCreateSessionLinkResponse.Error(errorCode),
                    ),
                )
            }
        val sessionKey: Aes256Key =
            calculateKey(keyAgreement, gatewayResponse.sessionPublicKey)
        sessions[gatewayResponse.sessionLinkId] = SessionLink(
            sessionId = createSessionLinkRequest.sessionId,
            key = sessionKey,
            applications = createSessionLinkRequest.applications
                .mapValues { it.value.toMutableSet() }
                .toMutableMap(),
        )
        return ClusterServerCreateSessionLinkResponse.Success(
            sessionLinkId = gatewayResponse.sessionLinkId,
            cryptogram = createCryptogram(
                cipher = Aes256(sessionKey),
                response = SessionServerCreateSessionLinkResponse.Success(
                    apiToken = gatewayResponse.apiToken,
                ),
            ),
        )
    }

    private fun createCryptogram(
        cipher: Aes256,
        response: SessionServerCreateSessionLinkResponse.Result,
    ): Cryptogram =
        cipher.encrypt(
            ProtoBuf.encodeToByteArray(
                serializer = SessionServerCreateSessionLinkResponseSerializer(),
                value = SessionServerCreateSessionLinkResponse(
                    result = response,
                ),
            ),
        )
}