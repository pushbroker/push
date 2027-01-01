module;
#include "hub.pb.h"
export module push.messages:hub.HubClientSessionLinkMessageEncoder;
import :CryptogramEncoder;
import :hub.HubClientSessionLinkMessage;

namespace push {
using push::exceptions::NotImplementedException;

namespace messages::hub {
export struct HubClientSessionLinkMessageEncoder {
    HubClientSessionLinkMessageEncoder() = delete;

    static void encode(
        const auto &message,
        const std::shared_ptr<HubClientSessionLinkMessage> &value
    ) {
        CryptogramEncoder::encode(message->mutable_cryptogram(), value->cryptogram);
    }
};
}
}