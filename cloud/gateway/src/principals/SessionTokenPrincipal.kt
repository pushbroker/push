package push.gateway.principals

import push.types.SessionId

@JvmInline
value class SessionTokenPrincipal(
    val id: SessionId,
)