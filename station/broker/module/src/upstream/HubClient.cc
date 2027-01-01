export module push.broker:upstream.HubClient;
import :net.WsClient;

import push.messages;

namespace push {
using messages::hub::HubClientMessage;
using messages::hub::HubClientMessageEncoder;
using messages::hub::HubServerMessage;
using messages::hub::HubServerMessageEncoder;

namespace broker {
using net::WsClient;
using net::WsFrame;
using net::WsFrameType;

namespace upstream {
class HubClient {
    WsClient _wsClient;

  public:
    HubClient(
        const std::string_view address,
        const std::uint16_t wsPort
    ) :
        _wsClient(address, wsPort) {
    }

    [[nodiscard]]
    int getSocketDescriptor() const {
        return _wsClient.getSocketDescriptor();
    }

    [[nodiscard]]
    bool tryReceive(std::shared_ptr<HubServerMessage> &entity) const {
        if (const std::optional<WsFrame> frame(_wsClient.receive()); frame.has_value()) {
            switch (frame.value().frameType) {
                case WsFrameType::Text:
                    break;
                case WsFrameType::Binary:
                    entity = HubServerMessageEncoder::decode(frame.value().content);
                    return true;
                case WsFrameType::Close:
                    sendFrame(WsFrameType::Close, Buffer());
                    break;
                case WsFrameType::Ping:
                    sendFrame(WsFrameType::Pong, frame.value().content);
                    break;
                case WsFrameType::Pong:
                    break;
            }
        }
        return false;
    }

    void send(const std::shared_ptr<HubClientMessage> &entity) const {
        sendFrame(WsFrameType::Binary, HubClientMessageEncoder::encode(entity));
    }

    void close() const {
        sendFrame(WsFrameType::Close, Buffer());
    }

  private:
    void sendFrame(
        const WsFrameType frameType,
        Buffer content
    ) const {
        const WsFrame frame(frameType, std::move(content));
        _wsClient.send(frame);
    }
};
}
}
}