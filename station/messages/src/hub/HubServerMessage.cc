export module push.messages:hub.HubServerMessage;

import std;
import push.common;

namespace push::messages::hub {
export struct HubServerMessage {
    const Uuid track;

    explicit HubServerMessage(Uuid track) :
        track(std::move(track)) {
    }

    virtual ~HubServerMessage() = default;
};
}