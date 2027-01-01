package push.messages

import push.types.NotificationId

class ToastNotificationMessage(
    id: NotificationId,
    scope: Scope,
    content: String,
    val title: String,
    val body: String,
) : NotificationMessage(id, scope, content)