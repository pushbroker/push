package push.messages.mq

import push.messages.NotificationMessage
import push.types.SessionId

class MqNotificationMessage(
    val sessionId: SessionId?,
    val notification: NotificationMessage,
) : MqMessage