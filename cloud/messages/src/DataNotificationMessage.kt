package push.messages

import push.types.NotificationId

class DataNotificationMessage(
    id: NotificationId,
    scope: Scope,
    content: String,
) : NotificationMessage(id, scope, content)