package push.cluster.handlers.client

import org.slf4j.Logger
import push.cluster.handlers.Handler
import push.messages.mq.MqMessage
import push.messages.mq.MqNotificationMessage

internal class MqMessageHandler(
    private val mqNotificationMessageHandler: Handler<MqNotificationMessage>
) : Handler<MqMessage> {
    context(logger: Logger)
    override suspend fun handle(input: MqMessage) {
        when (input) {
            is MqNotificationMessage -> mqNotificationMessageHandler.handle(input)
        }
    }
}