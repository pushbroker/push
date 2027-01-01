package push.messages.session.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.serialization.MappingSerializer
import push.messages.session.SessionClientCreateSessionLinkRequest
import push.types.ApplicationName

class SessionClientCreateSessionLinkRequestSerializer :
    MappingSerializer<SessionClientCreateSessionLinkRequest, push.messages.session.schema.SessionClientCreateSessionLinkRequest> {
    override val serializer: KSerializer<push.messages.session.schema.SessionClientCreateSessionLinkRequest>
        get() = push.messages.session.schema.SessionClientCreateSessionLinkRequest.serializer()

    override fun fromSerializable(
        value: push.messages.session.schema.SessionClientCreateSessionLinkRequest,
    ): SessionClientCreateSessionLinkRequest =
        SessionClientCreateSessionLinkRequest(
            sessionId = Convert.sessionId.from(value.sessionId),
            applications = Convert.from(value.projects)
                .mapKeys { (key, _) -> Convert.projectName.from(key) }
                .mapValues { (_, value) ->
                    Convert.from(value.applications, Convert.applicationName::from)
                },
            version = Convert.string.from(value.version),
        )

    override fun toSerializable(
        value: SessionClientCreateSessionLinkRequest,
    ): push.messages.session.schema.SessionClientCreateSessionLinkRequest =
        push.messages.session.schema.SessionClientCreateSessionLinkRequest(
            sessionId = Convert.sessionId.to(value.sessionId),
            projects = value.applications
                .mapKeys { it.key.value }
                .mapValues {
                    push.messages.session.schema.SessionClientCreateSessionLinkRequest.ApplicationsCollection(
                        it.value.map { applicationName: ApplicationName ->
                            applicationName.value
                        },
                    )
                },
            version = Convert.string.to(value.version),
        )
}

