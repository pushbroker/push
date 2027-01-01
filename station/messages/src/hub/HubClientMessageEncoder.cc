module;
#include "hub.pb.h"
export module push.messages:hub.HubClientMessageEncoder;
import :MessageEncoder;
import :InvalidDataException;
import :UuidEncoder;
import :hub.HubClientCreateSessionLinkRequestEncoder;
import :hub.HubClientMessage;
import :hub.HubClientSessionLinkMessageEncoder;

namespace push {
using exceptions::NotImplementedException;

namespace messages::hub {
export struct HubClientMessageEncoder : public MessageEncoder {
    HubClientMessageEncoder() = delete;

    [[nodiscard]]
    static Buffer encode(const std::shared_ptr<HubClientMessage> &value) {
        schema::HubClientMessage message;

        UuidEncoder::encode(message.mutable_track(), value->track);
        if (const std::shared_ptr<HubClientSessionLinkMessage> sessionLinkMessage(
                std::dynamic_pointer_cast<HubClientSessionLinkMessage>(value)
            );
            sessionLinkMessage != nullptr) {
            HubClientSessionLinkMessageEncoder::encode(message.mutable_session_link_message(), sessionLinkMessage);
        } else if (
            const std::shared_ptr<HubClientCreateSessionLinkRequest> createSessionLinkRequest(
                std::dynamic_pointer_cast<HubClientCreateSessionLinkRequest>(value)
            );
            createSessionLinkRequest != nullptr
        ) {
            HubClientCreateSessionLinkRequestEncoder::encode(
                message.mutable_create_session_link_request(), createSessionLinkRequest
            );
        } else {
            throw NotImplementedException("Encoding of {} is not implemented", typeid(*value).name());
        }

        return serialize(message);
    }
};
}
}