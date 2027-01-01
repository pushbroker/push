package push.messages.session

import push.messages.NotificationMessage

class SessionServerNotificationMessage(
    val notification: NotificationMessage,
) : SessionServerMessage