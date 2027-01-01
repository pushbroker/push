package push.cluster.handlers.server

import kotlinx.serialization.protobuf.ProtoBuf
import org.slf4j.Logger
import push.cluster.SessionLink
import push.cluster.handlers.ContextHandler
import push.cluster.handlers.Handler
import push.crypto.aes.Aes256
import push.messages.cluster.ClusterClientSessionLinkMessage
import push.messages.session.SessionClientAddApplicationRequest
import push.messages.session.SessionClientMessage
import push.messages.session.SessionClientRemoveApplicationRequest
import push.messages.session.serialization.SessionClientMessageSerializer
import push.types.SessionLinkId

internal class ClusterClientSessionLinkMessageHandler(
    private val sessions: Map<SessionLinkId, SessionLink>,
    private val addApplicationRequestHandler: ContextHandler<SessionClientAddApplicationRequest, SessionLink>,
    private val removeApplicationRequestHandler: ContextHandler<SessionClientRemoveApplicationRequest, SessionLink>,
) : Handler<ClusterClientSessionLinkMessage> {
    context(logger: Logger)
    override suspend fun handle(input: ClusterClientSessionLinkMessage) {
        val sessionLink: SessionLink =
            sessions[input.sessionLinkId] ?: return
        val message: SessionClientMessage =
            ProtoBuf.decodeFromByteArray(
                deserializer = SessionClientMessageSerializer(),
                bytes = Aes256(sessionLink.key).decrypt(input.cryptogram),
            )
        when (message) {
            is SessionClientAddApplicationRequest -> addApplicationRequestHandler.handle(message, sessionLink)
            is SessionClientRemoveApplicationRequest -> removeApplicationRequestHandler.handle(message, sessionLink)
        }
    }
}