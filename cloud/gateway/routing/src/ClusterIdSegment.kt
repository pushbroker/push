package push.gateway.api.routing

import push.ktor.route.Segment

class ClusterIdSegment(
    private val parent: Segment,
) {
    val sessions: ClusterSessionsSegment
        get() = ClusterSessionsSegment(parent)
}