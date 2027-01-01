module;
#include <cstdlib>
#include <openssl/evp.h>
export module push.broker:crypto.x25519.X25519PublicKey;
import :crypto.CryptoException;
import :crypto.x25519.X25519Key;

import push.common;

namespace push::broker::crypto::x25519 {
class X25519PublicKey : public X25519Key {
  public:
    explicit X25519PublicKey(EVP_PKEY *pkey) :
        X25519Key(pkey) {
    }

    explicit X25519PublicKey(const ArrayBuffer<keySize> &content) :
        X25519PublicKey(
            EVP_PKEY_new_raw_public_key(NID_X25519, nullptr, content.data<unsigned char>(), content.size())
        ) {
        if (getPKey() == nullptr)
            throw CryptoException::buildOpenSslError();
    }

    X25519PublicKey(const X25519PublicKey &other) = default;

    X25519PublicKey(X25519PublicKey &&other) noexcept :
        X25519Key(std::move(other)) {
    }

    X25519PublicKey &operator=(const X25519PublicKey &other) = default;

    X25519PublicKey &operator=(X25519PublicKey &&other) noexcept {
        X25519Key::operator=(std::move(other));
        return *this;
    }

    [[nodiscard]]
    ArrayBuffer<keySize> getContent() const {
        ArrayBuffer<keySize> buffer;
        std::size_t length(buffer.size());
        if (EVP_PKEY_get_raw_public_key(getPKey(), buffer.data<unsigned char>(), &length) == 0)
            throw CryptoException::buildOpenSslError();
        if (length != buffer.size())
            throw CryptoException("Expected key size {} but {}", buffer.size(), length);
        return buffer;
    }
};
}