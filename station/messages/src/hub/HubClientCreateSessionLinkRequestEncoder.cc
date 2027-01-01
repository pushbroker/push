module;
#include "hub.pb.h"
export module push.messages:hub.HubClientCreateSessionLinkRequestEncoder;
import :CryptogramEncoder;
import :PublicKeyEncoder;
import :hub.HubClientCreateSessionLinkRequest;

namespace push::messages::hub {
export struct HubClientCreateSessionLinkRequestEncoder {
    HubClientCreateSessionLinkRequestEncoder() = delete;

    static void encode(
        const auto &message,
        const std::shared_ptr<HubClientCreateSessionLinkRequest> &value
    ) {
        PublicKeyEncoder::encode(message->mutable_ephemeral_key(), value->ephemeralKey);
        CryptogramEncoder::encode(message->mutable_cryptogram(), value->cryptogram);
    }
};
}