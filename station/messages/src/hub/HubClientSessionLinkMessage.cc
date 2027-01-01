export module push.messages:hub.HubClientSessionLinkMessage;
import :Cryptogram;
import :hub.HubClientMessage;

namespace push::messages::hub {
export struct HubClientSessionLinkMessage : public HubClientMessage {
    const Cryptogram cryptogram;

    HubClientSessionLinkMessage(
        Uuid track,
        Cryptogram cryptogram
    ) :
        HubClientMessage(std::move(track)),
        cryptogram(std::move(cryptogram)) {
    }
};
}