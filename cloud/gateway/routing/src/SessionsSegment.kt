package push.gateway.api.routing

import push.ktor.route.RootSegment

class SessionsSegment : RootSegment("sessions") {
    fun withIdByAuth(): SessionIdSegment =
        SessionIdSegment(parent = this)
}