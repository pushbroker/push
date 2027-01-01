package push.gateway.api.routing

import push.ktor.route.NestedSegment
import push.ktor.route.Segment

class ClusterSessionsSegment(
    parent: Segment,
) : NestedSegment(parent, "sessions") {
    val links: ClusterSessionsLinksSegment
        get() = ClusterSessionsLinksSegment(this)
}