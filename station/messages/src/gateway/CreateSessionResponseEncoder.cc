module;
#include "gateway.pb.h"
export module push.messages:gateway.CreateSessionResponseEncoder;
import :MessageEncoder;
import :UuidEncoder;
import :gateway.CreateSessionResponse;

namespace push::messages::gateway {
export struct CreateSessionResponseEncoder : public MessageEncoder {
    CreateSessionResponseEncoder() = delete;

    static CreateSessionResponse decode(const Buffer &buffer) {
        const schema::CreateSessionResponse response(deserialize<schema::CreateSessionResponse>(buffer));

        const Uuid sessionId(UuidEncoder::decode(response.session_id()));
        return CreateSessionResponse(sessionId);
    }
};
}