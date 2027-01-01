package push.messages.session

import push.types.ApplicationName
import push.types.ProjectName

class SessionClientRemoveApplicationRequest(
    val project: ProjectName,
    val application: ApplicationName,
) : SessionClientMessage