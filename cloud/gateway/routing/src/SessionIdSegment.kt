package push.gateway.api.routing

import push.ktor.route.Segment

class SessionIdSegment(
    private val parent: Segment,
) {
    val deliveries: DeliveriesSegment
        get() = DeliveriesSegment(parent)
}