package push.messages.mq.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.mq.MqMessage
import push.messages.mq.MqNotificationMessage
import push.messages.serialization.MappingSerializer

class MqMessageSerializer :
    MappingSerializer<MqMessage, push.messages.mq.schema.MqMessage> {
    override val serializer: KSerializer<push.messages.mq.schema.MqMessage>
        get() = push.messages.mq.schema.MqMessage.serializer()

    override fun fromSerializable(value: push.messages.mq.schema.MqMessage): MqMessage =
        when (val message = Convert.from(value.message)) {
            is push.messages.mq.schema.MqMessage.OneOfMessage.Notification ->
                MqNotificationMessage(
                    sessionId = Convert.sessionId.optionalFrom(message.notification.sessionId),
                    notification = Convert.notificationMessage.from(message.notification.notification),
                )
        }

    override fun toSerializable(value: MqMessage): push.messages.mq.schema.MqMessage =
        push.messages.mq.schema.MqMessage(
            when (value) {
                is MqNotificationMessage ->
                    push.messages.mq.schema.MqMessage.OneOfMessage.Notification(
                        push.messages.mq.schema.MqNotificationMessage(
                            sessionId = Convert.sessionId.optionalTo(value.sessionId),
                            notification = Convert.notificationMessage.to(value.notification),
                        ),
                    )
            },
        )
}