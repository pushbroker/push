package push.gateway.api.routing

import push.ktor.route.RootSegment

class ClustersSegment : RootSegment("clusters") {
    fun withIdByAuth(): ClusterIdSegment =
        ClusterIdSegment(parent = this)
}