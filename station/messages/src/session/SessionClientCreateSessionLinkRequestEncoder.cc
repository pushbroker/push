export module push.messages:session.SessionClientCreateSessionLinkRequestEncoder;
import :MessageEncoder;
import :session.SessionClientCreateSessionLinkRequest;

namespace push::messages::session {
export struct SessionClientCreateSessionLinkRequestEncoder : public MessageEncoder {
    SessionClientCreateSessionLinkRequestEncoder() = delete;

    [[nodiscard]]
    static Buffer encode(const SessionClientCreateSessionLinkRequest &value);
};
}