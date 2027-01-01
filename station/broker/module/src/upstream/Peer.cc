export module push.broker:upstream.Peer;
import :crypto.x25519.X25519PublicKey;

namespace push::broker {
using crypto::x25519::X25519PublicKey;

namespace upstream {
struct Peer {
    std::string address;
    std::uint16_t wsPort;
    X25519PublicKey publicKey;

    Peer(
        std::string address,
        const std::uint16_t wsPort,
        X25519PublicKey publicKey
    ) :
        address(std::move(address)),
        wsPort(wsPort),
        publicKey(std::move(publicKey)) {
    }

    bool operator==(const Peer &other) const {
        return address == other.address && wsPort == other.wsPort;
    }
};
}
}