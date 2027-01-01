export module push.messages:session.SessionServerCreateSessionLinkErrorResponse;
import :session.SessionServerCreateSessionLinkResponse;

namespace push::messages::session {
export struct SessionServerCreateSessionLinkErrorResponse : public SessionServerCreateSessionLinkResponse {
    enum class Code {
        Unspecified = 0,
        TryAgain = 1,
        InvalidSession = 2,
    };

    Code code;

    explicit SessionServerCreateSessionLinkErrorResponse(const Code code) :
        code(code) {
    }
};
}