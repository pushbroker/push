module;
#include <cstdlib>
#include <openssl/evp.h>
export module push.broker:crypto.KeyAgreement;
import :crypto.aes.Aes256Key;
import :crypto.x25519.X25519PrivateKey;
import :crypto.x25519.X25519PublicKey;

namespace push::broker {
using crypto::aes::Aes256Key;
using crypto::x25519::X25519PrivateKey;
using crypto::x25519::X25519PublicKey;

namespace crypto {
class KeyAgreement {
    X25519PrivateKey _hostKey;

  public:
    explicit KeyAgreement(X25519PrivateKey hostKey) :
        _hostKey(std::move(hostKey)) {
    }

    [[nodiscard]]
    Aes256Key calculate(const X25519PublicKey &peerKey) const {
        const std::unique_ptr<EVP_PKEY_CTX, decltype(&EVP_PKEY_CTX_free)> context(
            EVP_PKEY_CTX_new_from_pkey(nullptr, _hostKey.getPKey(), nullptr), EVP_PKEY_CTX_free
        );
        if (!context)
            throw CryptoException::buildOpenSslError();
        if (EVP_PKEY_derive_init(context.get()) != 1)
            throw CryptoException::buildOpenSslError();
        if (EVP_PKEY_derive_set_peer(context.get(), peerKey.getPKey()) != 1)
            throw CryptoException::buildOpenSslError();

        ArrayBuffer<Aes256Key::keySize> buffer;
        std::size_t length(buffer.size());
        if (EVP_PKEY_derive(context.get(), buffer.data<unsigned char>(), &length) != 1)
            throw CryptoException::buildOpenSslError();
        if (length != buffer.size())
            throw CryptoException("Invalid key length ({})", length);
        return Aes256Key(buffer);
    }
};
}
}