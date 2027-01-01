export module push.messages:session.SessionServerCreateSessionLinkResponseEncoder;
import :MessageEncoder;
import :session.SessionServerCreateSessionLinkResponse;

import push.common;

namespace push::messages::session {
export struct SessionServerCreateSessionLinkResponseEncoder : public MessageEncoder {
    SessionServerCreateSessionLinkResponseEncoder() = delete;

    [[nodiscard]]
    static std::shared_ptr<SessionServerCreateSessionLinkResponse> decode(const Buffer &buffer);
};
}