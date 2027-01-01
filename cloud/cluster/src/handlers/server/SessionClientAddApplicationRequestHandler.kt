package push.cluster.handlers.server

import org.slf4j.Logger
import push.cluster.SessionLink
import push.cluster.handlers.ContextHandler
import push.messages.session.SessionClientAddApplicationRequest

internal class SessionClientAddApplicationRequestHandler :
    ContextHandler<SessionClientAddApplicationRequest, SessionLink> {
    context(logger: Logger)
    override suspend fun handle(input: SessionClientAddApplicationRequest, arg: SessionLink) {
        val isAdded: Boolean =
            arg.applications
                .getOrPut(input.project, ::mutableSetOf)
                .add(input.application)
        logger.debug("Application {}:{} was{} added", input.project, input.application, if (isAdded) "" else " not")
    }
}