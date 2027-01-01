export module push.messages:session.SessionServerCreateSessionLinkSuccessResponse;
import :session.SessionServerCreateSessionLinkResponse;

import push.common;

namespace push::messages::session {
export struct SessionServerCreateSessionLinkSuccessResponse : public SessionServerCreateSessionLinkResponse {
    Buffer apiToken;

    explicit SessionServerCreateSessionLinkSuccessResponse(Buffer apiToken) :
        apiToken(std::move(apiToken)) {
    }
};
}