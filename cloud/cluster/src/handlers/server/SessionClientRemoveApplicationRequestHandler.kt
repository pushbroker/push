package push.cluster.handlers.server

import org.slf4j.Logger
import push.cluster.SessionLink
import push.cluster.handlers.ContextHandler
import push.messages.session.SessionClientRemoveApplicationRequest
import push.types.ApplicationName

internal class SessionClientRemoveApplicationRequestHandler :
    ContextHandler<SessionClientRemoveApplicationRequest, SessionLink> {
    context(logger: Logger)
    override suspend fun handle(input: SessionClientRemoveApplicationRequest, arg: SessionLink) {
        var isRemoved = false
        arg.applications[input.project]?.let { applications: MutableSet<ApplicationName> ->
            isRemoved = applications.remove(input.application)
            if (isRemoved && applications.isEmpty())
                arg.applications.remove(input.project)
        }
        logger.debug("Application {}:{} was{} removed", input.project, input.application, if (isRemoved) "" else " not")
    }
}