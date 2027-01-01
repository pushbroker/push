package push.gateway.principals

import push.types.ProjectId
import push.types.ProjectName

data class JwtPrincipal(
    val projectId: ProjectId,
    val projectName: ProjectName,
)