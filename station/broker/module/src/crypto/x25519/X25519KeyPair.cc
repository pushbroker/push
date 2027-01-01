module;
#include <cstdlib>
#include <openssl/evp.h>
export module push.broker:crypto.x25519.X25519KeyPair;
import :crypto.x25519.X25519PrivateKey;
import :crypto.x25519.X25519PublicKey;

namespace push::broker::crypto::x25519 {
class X25519KeyPair {
    X25519PrivateKey _privateKey;
    X25519PublicKey _publicKey;

    explicit X25519KeyPair(EVP_PKEY *pkey) :
        _privateKey(pkey),
        _publicKey(EVP_PKEY_dup(pkey)) {
    }

  public:
    [[nodiscard]]
    X25519PrivateKey getPrivateKey() const {
        return _privateKey;
    }

    [[nodiscard]]
    X25519PublicKey getPublicKey() const {
        return _publicKey;
    }

    [[nodiscard]]
    static X25519KeyPair generate() {
        return X25519KeyPair(EVP_PKEY_Q_keygen(nullptr, nullptr, SN_X25519));
    }
};
}