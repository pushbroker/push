package push.messages.session

import kotlinx.serialization.Serializable
import push.messages.session.serialization.SessionServerCreateSessionLinkResponseSerializer
import push.types.ApiToken

@Serializable(SessionServerCreateSessionLinkResponseSerializer::class)
class SessionServerCreateSessionLinkResponse(
    val result: Result,
) {
    sealed interface Result

    class Success(
        val apiToken: ApiToken,
    ) : Result

    class Error(
        val code: Code,
    ) : Result {
        enum class Code(val value: Int) {
            Unspecified(0),
            TryAgain(1),
            InvalidSession(2),
        }
    }
}