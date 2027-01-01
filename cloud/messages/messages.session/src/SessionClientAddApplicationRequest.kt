package push.messages.session

import push.types.ApplicationName
import push.types.ProjectName

class SessionClientAddApplicationRequest(
    val project: ProjectName,
    val application: ApplicationName,
) : SessionClientMessage