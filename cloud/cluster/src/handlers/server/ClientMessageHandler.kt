package push.cluster.handlers.server

import org.slf4j.Logger
import push.cluster.handlers.Handler
import push.infrastructure.LoggerMdc
import push.messages.cluster.ClusterClientCreateSessionLinkRequest
import push.messages.cluster.ClusterClientMessage
import push.messages.cluster.ClusterClientRemoveSessionLinkRequest
import push.messages.cluster.ClusterClientSessionLinkMessage

internal class ClientMessageHandler(
    private val sessionLinkMessageHandler: Handler<ClusterClientSessionLinkMessage>,
    private val createSessionLinkRequestHandler: Handler<ClusterClientCreateSessionLinkRequest>,
    private val removeSessionLinkRequestHandler: Handler<ClusterClientRemoveSessionLinkRequest>,
) : Handler<ClusterClientMessage> {
    context(logger: Logger)
    override suspend fun handle(input: ClusterClientMessage) {
        LoggerMdc.contextParameters(
            {
                setTrack(input.track)
            },
        ) {
            when (input) {
                is ClusterClientSessionLinkMessage -> sessionLinkMessageHandler.handle(input)
                is ClusterClientCreateSessionLinkRequest -> createSessionLinkRequestHandler.handle(input)
                is ClusterClientRemoveSessionLinkRequest -> removeSessionLinkRequestHandler.handle(input)
            }
        }
    }
}