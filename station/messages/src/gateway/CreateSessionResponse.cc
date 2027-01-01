export module push.messages:gateway.CreateSessionResponse;

import std;
import push.common;

namespace push::messages::gateway {
export struct CreateSessionResponse {
    Uuid sessionId;

    explicit CreateSessionResponse(Uuid sessionId) :
        sessionId(std::move(sessionId)) {
    }
};
}