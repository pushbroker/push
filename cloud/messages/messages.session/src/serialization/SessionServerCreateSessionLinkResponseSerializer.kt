package push.messages.session.serialization

import kotlinx.serialization.KSerializer
import push.messages.Convert
import push.messages.serialization.MappingSerializer
import push.messages.session.SessionServerCreateSessionLinkResponse

class SessionServerCreateSessionLinkResponseSerializer :
    MappingSerializer<SessionServerCreateSessionLinkResponse, push.messages.session.schema.SessionServerCreateSessionLinkResponse> {
    override val serializer: KSerializer<push.messages.session.schema.SessionServerCreateSessionLinkResponse>
        get() = push.messages.session.schema.SessionServerCreateSessionLinkResponse.serializer()

    override fun fromSerializable(
        value: push.messages.session.schema.SessionServerCreateSessionLinkResponse,
    ): SessionServerCreateSessionLinkResponse =
        SessionServerCreateSessionLinkResponse(
            result = when (val result = Convert.from(value.result)) {
                is push.messages.session.schema.SessionServerCreateSessionLinkResponse.OneOfResult.Success ->
                    SessionServerCreateSessionLinkResponse.Success(
                        apiToken = Convert.apiToken.from(result.success.apiToken),
                    )

                is push.messages.session.schema.SessionServerCreateSessionLinkResponse.OneOfResult.Error ->
                    SessionServerCreateSessionLinkResponse.Error(
                        code = when (result.error.code) {
                            push.messages.session.schema.SessionServerCreateSessionLinkResponse.Error.Code.UNSPECIFIED ->
                                SessionServerCreateSessionLinkResponse.Error.Code.Unspecified

                            push.messages.session.schema.SessionServerCreateSessionLinkResponse.Error.Code.TRY_AGAIN ->
                                SessionServerCreateSessionLinkResponse.Error.Code.TryAgain

                            push.messages.session.schema.SessionServerCreateSessionLinkResponse.Error.Code.INVALID_SESSION ->
                                SessionServerCreateSessionLinkResponse.Error.Code.InvalidSession
                        },
                    )
            },
        )

    override fun toSerializable(
        value: SessionServerCreateSessionLinkResponse,
    ): push.messages.session.schema.SessionServerCreateSessionLinkResponse =
        push.messages.session.schema.SessionServerCreateSessionLinkResponse(
            result = when (val result = value.result) {
                is SessionServerCreateSessionLinkResponse.Success ->
                    push.messages.session.schema.SessionServerCreateSessionLinkResponse.OneOfResult.Success(
                        success = push.messages.session.schema.SessionServerCreateSessionLinkResponse.Success(
                            apiToken = Convert.apiToken.to(result.apiToken),
                        ),
                    )

                is SessionServerCreateSessionLinkResponse.Error ->
                    push.messages.session.schema.SessionServerCreateSessionLinkResponse.OneOfResult.Error(
                        error = push.messages.session.schema.SessionServerCreateSessionLinkResponse.Error(
                            code = when (result.code) {
                                SessionServerCreateSessionLinkResponse.Error.Code.Unspecified ->
                                    push.messages.session.schema.SessionServerCreateSessionLinkResponse.Error.Code.UNSPECIFIED

                                SessionServerCreateSessionLinkResponse.Error.Code.TryAgain ->
                                    push.messages.session.schema.SessionServerCreateSessionLinkResponse.Error.Code.TRY_AGAIN

                                SessionServerCreateSessionLinkResponse.Error.Code.InvalidSession ->
                                    push.messages.session.schema.SessionServerCreateSessionLinkResponse.Error.Code.INVALID_SESSION
                            },
                        ),
                    )
            },
        )
}