export module push.messages:hub.HubClientCreateSessionLinkRequest;
import :Cryptogram;
import :PublicKey;
import :hub.HubClientMessage;

namespace push::messages::hub {
export struct HubClientCreateSessionLinkRequest : public HubClientMessage {
    PublicKey ephemeralKey;
    Cryptogram cryptogram;

    HubClientCreateSessionLinkRequest(
        Uuid track,
        PublicKey ephemeralKey,
        Cryptogram cryptogram
    ) :
        HubClientMessage(std::move(track)),
        ephemeralKey(std::move(ephemeralKey)),
        cryptogram(std::move(cryptogram)) {
    }
};
}