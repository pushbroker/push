module;
#include "gateway.pb.h"
export module push.messages:gateway.CreateSessionRequestEncoder;
import :MessageEncoder;
import :PublicKeyEncoder;
import :gateway.CreateSessionRequest;

namespace push::messages::gateway {
export struct CreateSessionRequestEncoder : public MessageEncoder {
    CreateSessionRequestEncoder() = delete;

    [[nodiscard]]
    static Buffer encode(const CreateSessionRequest &value) {
        schema::CreateSessionRequest request;
        PublicKeyEncoder::encode(request.mutable_public_key(), value.publicKey);
        return serialize(request);
    }
};
}