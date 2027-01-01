module;
#include "hub.pb.h"
module push.messages;

namespace push::messages::hub {
std::shared_ptr<HubServerMessage> HubServerMessageEncoder::decode(const Buffer &buffer) {
    const schema::HubServerMessage message(deserialize<schema::HubServerMessage>(buffer));

    switch (message.message_case()) {
        case schema::HubServerMessage::kSessionLinkMessage:
            return std::make_shared<HubServerSessionLinkMessage>(
                UuidEncoder::decode(message.track()),
                CryptogramEncoder::decode(message.session_link_message().cryptogram())
            );
        case schema::HubServerMessage::kCreateSessionLinkResponse:
            return std::make_shared<HubServerCreateSessionLinkResponse>(
                UuidEncoder::decode(message.track()),
                CryptogramEncoder::decode(message.create_session_link_response().cryptogram())
            );
        case schema::HubServerMessage::MESSAGE_NOT_SET:
            throw InvalidDataException::caseNotSet<schema::HubServerMessage::MessageCase>();
    }
    throw InvalidDataException::unexpectedCase<schema::HubServerMessage::MessageCase>(message.message_case());
}
}