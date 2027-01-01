module;
#include <openssl/evp.h>
export module push.broker:crypto.x25519.X25519Key;

namespace push::broker::crypto::x25519 {
class X25519Key {
  protected:
    static constexpr std::size_t keySize = 32;

  private:
    EVP_PKEY *_pkey;

  protected:
    explicit X25519Key(EVP_PKEY *pkey) :
        _pkey(pkey) {
    }

  public:
    X25519Key(const X25519Key &other) :
        _pkey(EVP_PKEY_dup(other._pkey)) {
    }

    X25519Key(X25519Key &&other) noexcept :
        _pkey(other._pkey) {
        other._pkey = nullptr;
    }

    X25519Key &operator=(const X25519Key &other) {
        if (this != &other) {
            EVP_PKEY_free(_pkey);
            _pkey = EVP_PKEY_dup(_pkey);
        }
        return *this;
    }

    X25519Key &operator=(X25519Key &&other) noexcept {
        if (this != &other) {
            EVP_PKEY_free(_pkey);
            _pkey = other._pkey;
            other._pkey = nullptr;
        }
        return *this;
    }

    virtual ~X25519Key() {
        EVP_PKEY_free(_pkey);
    }

    [[nodiscard]]
    EVP_PKEY *getPKey() const {
        return _pkey;
    }
};
}