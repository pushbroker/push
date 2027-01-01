export module push.messages:session.SessionServerMessageEncoder;
import :MessageEncoder;
import :session.SessionServerMessage;

import push.common;

namespace push::messages::session {
export struct SessionServerMessageEncoder : public MessageEncoder {
    SessionServerMessageEncoder() = delete;

    [[nodiscard]]
    static std::shared_ptr<SessionServerMessage> decode(const Buffer &buffer);
};
}