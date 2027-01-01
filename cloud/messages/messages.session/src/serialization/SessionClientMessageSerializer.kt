package push.messages.session.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.serialization.MappingSerializer
import push.messages.session.SessionClientAddApplicationRequest
import push.messages.session.SessionClientMessage
import push.messages.session.SessionClientRemoveApplicationRequest

class SessionClientMessageSerializer :
    MappingSerializer<SessionClientMessage, push.messages.session.schema.SessionClientMessage> {
    override val serializer: KSerializer<push.messages.session.schema.SessionClientMessage>
        get() = push.messages.session.schema.SessionClientMessage.serializer()

    override fun fromSerializable(
        value: push.messages.session.schema.SessionClientMessage,
    ): SessionClientMessage =
        when (val message = Convert.from(value.message)) {
            is push.messages.session.schema.SessionClientMessage.OneOfMessage.AddApplicationRequest ->
                with(message.addApplicationRequest) {
                    SessionClientAddApplicationRequest(
                        project = Convert.projectName.from(project),
                        application = Convert.applicationName.from(application),
                    )
                }

            is push.messages.session.schema.SessionClientMessage.OneOfMessage.RemoveApplicationRequest ->
                with(message.removeApplicationRequest) {
                    SessionClientRemoveApplicationRequest(
                        project = Convert.projectName.from(project),
                        application = Convert.applicationName.from(application),
                    )
                }
        }

    override fun toSerializable(
        value: SessionClientMessage,
    ): push.messages.session.schema.SessionClientMessage =
        push.messages.session.schema.SessionClientMessage(
            when (value) {
                is SessionClientAddApplicationRequest ->
                    push.messages.session.schema.SessionClientMessage.OneOfMessage.AddApplicationRequest(
                        push.messages.session.schema.SessionClientMessage.AddApplicationRequest(
                            project = Convert.projectName.to(value.project),
                            application = Convert.applicationName.to(value.application),
                        ),
                    )

                is SessionClientRemoveApplicationRequest ->
                    push.messages.session.schema.SessionClientMessage.OneOfMessage.RemoveApplicationRequest(
                        push.messages.session.schema.SessionClientMessage.RemoveApplicationRequest(
                            project = Convert.projectName.to(value.project),
                            application = Convert.applicationName.to(value.application),
                        ),
                    )
            },
        )
}