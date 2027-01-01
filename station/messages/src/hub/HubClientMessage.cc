export module push.messages:hub.HubClientMessage;

import std;
import push.common;

namespace push::messages::hub {
export struct HubClientMessage {
    Uuid track;

    explicit HubClientMessage(Uuid track) :
        track(std::move(track)) {
    }

    HubClientMessage(const HubClientMessage &other) = default;

    HubClientMessage(HubClientMessage &&other) noexcept = default;

    HubClientMessage &operator=(const HubClientMessage &other) = default;

    HubClientMessage &operator=(HubClientMessage &&other) noexcept = default;

    virtual ~HubClientMessage() = default;
};
}