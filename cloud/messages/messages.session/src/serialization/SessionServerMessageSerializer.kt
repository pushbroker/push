package push.messages.session.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.serialization.MappingSerializer
import push.messages.session.SessionServerMessage
import push.messages.session.SessionServerNotificationMessage

class SessionServerMessageSerializer :
    MappingSerializer<SessionServerMessage, push.messages.session.schema.SessionServerMessage> {
    override val serializer: KSerializer<push.messages.session.schema.SessionServerMessage>
        get() = push.messages.session.schema.SessionServerMessage.serializer()

    override fun fromSerializable(
        value: push.messages.session.schema.SessionServerMessage,
    ): SessionServerMessage =
        when (val message = Convert.from(value.message)) {
            is push.messages.session.schema.SessionServerMessage.OneOfMessage.Notification ->
                SessionServerNotificationMessage(
                    notification = Convert.notificationMessage.from(message.notification),
                )
        }

    override fun toSerializable(
        value: SessionServerMessage,
    ): push.messages.session.schema.SessionServerMessage =
        push.messages.session.schema.SessionServerMessage(
            when (value) {
                is SessionServerNotificationMessage ->
                    push.messages.session.schema.SessionServerMessage.OneOfMessage.Notification(
                        notification = Convert.notificationMessage.to(value.notification),
                    )
            },
        )
}