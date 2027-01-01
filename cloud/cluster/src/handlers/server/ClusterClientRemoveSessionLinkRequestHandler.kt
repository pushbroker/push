package push.cluster.handlers.server

import org.slf4j.Logger
import push.cluster.SessionLink
import push.cluster.handlers.Handler
import push.messages.cluster.ClusterClientRemoveSessionLinkRequest
import push.types.SessionLinkId

internal class ClusterClientRemoveSessionLinkRequestHandler(
    private val sessions: MutableMap<SessionLinkId, SessionLink>,
) : Handler<ClusterClientRemoveSessionLinkRequest> {
    context(logger: Logger)
    override suspend fun handle(input: ClusterClientRemoveSessionLinkRequest) {
        sessions.remove(input.sessionLinkId)
    }
}