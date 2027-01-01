package push.gateway.api.routing

import push.ktor.route.NestedSegment
import push.ktor.route.Segment

class DeliveriesSegment(
    parent: Segment,
) : NestedSegment(parent, name = "deliveries")