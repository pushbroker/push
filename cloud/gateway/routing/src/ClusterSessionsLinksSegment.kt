package push.gateway.api.routing

import push.ktor.route.NestedSegment
import push.ktor.route.Segment

class ClusterSessionsLinksSegment(
    parent: Segment,
) : NestedSegment(parent, "links")