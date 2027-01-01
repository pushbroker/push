export module push.broker:net.WsFrame;
import :net.WsFrameType;

import push.common;

namespace push::broker::net {
struct WsFrame {
    WsFrameType frameType;
    Buffer content;

    WsFrame(
        const WsFrameType frameType,
        Buffer content
    ) :
        frameType(frameType),
        content(std::move(content)) {
    }
};
}