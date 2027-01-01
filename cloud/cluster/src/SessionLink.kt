package push.cluster

import push.crypto.aes.Aes256Key
import push.types.ApplicationName
import push.types.ProjectName
import push.types.SessionId

data class SessionLink(
    val sessionId: SessionId,
    val key: Aes256Key,
    val applications: MutableMap<ProjectName, MutableSet<ApplicationName>>,
)
