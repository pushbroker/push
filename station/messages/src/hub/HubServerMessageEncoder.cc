export module push.messages:hub.HubServerMessageEncoder;
import :MessageEncoder;
import :hub.HubServerMessage;

namespace push::messages::hub {
export struct HubServerMessageEncoder : public MessageEncoder {
    HubServerMessageEncoder() = delete;

    [[nodiscard]]
    static std::shared_ptr<HubServerMessage> decode(const Buffer &buffer);
};
}