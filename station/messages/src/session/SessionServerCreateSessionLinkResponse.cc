export module push.messages:session.SessionServerCreateSessionLinkResponse;

import std;

namespace push::messages::session {
export struct SessionServerCreateSessionLinkResponse {
    SessionServerCreateSessionLinkResponse() = default;

    SessionServerCreateSessionLinkResponse(const SessionServerCreateSessionLinkResponse &other) = default;

    SessionServerCreateSessionLinkResponse(SessionServerCreateSessionLinkResponse &&other) noexcept = default;

    SessionServerCreateSessionLinkResponse &operator=(const SessionServerCreateSessionLinkResponse &other) = default;

    SessionServerCreateSessionLinkResponse &
    operator=(SessionServerCreateSessionLinkResponse &&other) noexcept = default;

    virtual ~SessionServerCreateSessionLinkResponse() = default;
};
}