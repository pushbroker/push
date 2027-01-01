package push.messages.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.DataNotificationMessage
import push.messages.NotificationMessage
import push.messages.ToastNotificationMessage

class NotificationMessageSerializer :
    MappingSerializer<NotificationMessage, push.messages.schema.NotificationMessage> {
    override val serializer: KSerializer<push.messages.schema.NotificationMessage>
        get() = push.messages.schema.NotificationMessage.serializer()

    override fun fromSerializable(
        value: push.messages.schema.NotificationMessage,
    ): NotificationMessage {
        val scope: NotificationMessage.Scope =
            Convert.from(value.scope) {
                NotificationMessage.Scope(
                    project = Convert.projectName.from(project),
                    application = Convert.applicationName.from(application),
                    instance = Convert.instanceName.optionalFrom(instance),
                )
            }
        return when (val notification = Convert.from(value.notification)) {
            is push.messages.schema.NotificationMessage.OneOfNotification.Data ->
                DataNotificationMessage(
                    id = Convert.notificationId.from(value.id),
                    scope = scope,
                    content = Convert.string.from(notification.data.content),
                )

            is push.messages.schema.NotificationMessage.OneOfNotification.Toast ->
                ToastNotificationMessage(
                    id = Convert.notificationId.from(value.id),
                    scope = scope,
                    content = Convert.string.from(notification.toast.content),
                    title = Convert.string.from(notification.toast.title),
                    body = Convert.string.from(notification.toast.body),
                )
        }
    }

    override fun toSerializable(
        value: NotificationMessage,
    ): push.messages.schema.NotificationMessage {
        return push.messages.schema.NotificationMessage(
            id = Convert.notificationId.to(value.id),
            scope = push.messages.schema.NotificationMessage.Scope(
                project = Convert.projectName.to(value.scope.project),
                application = Convert.applicationName.to(value.scope.application),
                instance = Convert.instanceName.optionalTo(value.scope.instance),
            ),
            notification = when (value) {
                is DataNotificationMessage ->
                    push.messages.schema.NotificationMessage.OneOfNotification.Data(
                        push.messages.schema.NotificationMessage.Data(
                            content = Convert.string.to(value.content),
                        ),
                    )

                is ToastNotificationMessage ->
                    push.messages.schema.NotificationMessage.OneOfNotification.Toast(
                        push.messages.schema.NotificationMessage.Toast(
                            content = Convert.string.to(value.content),
                            title = Convert.string.to(value.title),
                            body = Convert.string.to(value.body),
                        ),
                    )
            },
        )
    }
}