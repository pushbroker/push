package push.gateway.principals

import push.types.ClusterId

@JvmInline
value class ClusterTokenPrincipal(
    val id: ClusterId,
)