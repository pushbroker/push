export module push.messages:gateway.CreateSessionRequest;
import :PublicKey;

namespace push::messages::gateway {
export struct CreateSessionRequest {
    PublicKey publicKey;

    explicit CreateSessionRequest(PublicKey publicKey) :
        publicKey(std::move(publicKey)) {
    }
};
}