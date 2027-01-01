export module push.messages:hub.HubServerCreateSessionLinkResponse;
import :Cryptogram;
import :hub.HubServerMessage;

namespace push::messages::hub {
export struct HubServerCreateSessionLinkResponse : public HubServerMessage {
    Cryptogram cryptogram;

    HubServerCreateSessionLinkResponse(
        Uuid track,
        Cryptogram cryptogram
    ) :
        HubServerMessage(std::move(track)),
        cryptogram(std::move(cryptogram)) {
    }
};
}