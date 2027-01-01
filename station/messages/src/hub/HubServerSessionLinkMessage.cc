export module push.messages:hub.HubServerSessionLinkMessage;
import :Cryptogram;
import :hub.HubServerMessage;

namespace push::messages::hub {
export struct HubServerSessionLinkMessage : public HubServerMessage {
    const Cryptogram cryptogram;

    HubServerSessionLinkMessage(
        Uuid track,
        Cryptogram cryptogram
    ) :
        HubServerMessage(std::move(track)),
        cryptogram(std::move(cryptogram)) {
    }
};
}