package push.messages.session

import kotlinx.serialization.Serializable
import push.messages.session.serialization.SessionClientCreateSessionLinkRequestSerializer
import push.types.ApplicationName
import push.types.ProjectName
import push.types.SessionId

@Serializable(SessionClientCreateSessionLinkRequestSerializer::class)
class SessionClientCreateSessionLinkRequest(
    val sessionId: SessionId,
    val applications: Map<ProjectName, List<ApplicationName>>,
    val version: String,
)