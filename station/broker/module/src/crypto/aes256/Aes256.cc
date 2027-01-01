module;
#include <cstdlib>
#include <openssl/core_names.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
export module push.broker:crypto.aes.Aes256;
import :crypto.CryptoException;
import :crypto.aes.Aes256Key;

import push.common;
import push.messages;

namespace push {
using messages::Cryptogram;

namespace broker::crypto::aes {
export class Aes256 {
    EVP_CIPHER_CTX *_cipherContext;
    std::size_t _ivSize;

  public:
    explicit Aes256(const Aes256Key &key) :
        _cipherContext(init(key)),
        _ivSize(EVP_CIPHER_CTX_get_iv_length(_cipherContext)) {
    }

    Aes256(const Aes256 &other) :
        _cipherContext(EVP_CIPHER_CTX_dup(other._cipherContext)),
        _ivSize(other._ivSize) {
    }

    Aes256(Aes256 &&other) noexcept :
        _cipherContext(other._cipherContext),
        _ivSize(other._ivSize) {
        other._cipherContext = nullptr;
    }

    virtual ~Aes256() {
        EVP_CIPHER_CTX_free(_cipherContext);
    }

    Aes256 &operator=(const Aes256 &other) {
        if (this == &other)
            return *this;
        EVP_CIPHER_CTX_free(_cipherContext);
        _cipherContext = EVP_CIPHER_CTX_dup(other._cipherContext);
        _ivSize = other._ivSize;
        return *this;
    }

    Aes256 &operator=(Aes256 &&other) noexcept {
        if (this == &other)
            return *this;
        EVP_CIPHER_CTX_free(_cipherContext);
        _cipherContext = other._cipherContext;
        _ivSize = other._ivSize;
        other._cipherContext = nullptr;
        return *this;
    }

    [[nodiscard]]
    Cryptogram encrypt(const Buffer &plain) const {
        Buffer iv(_ivSize);
        if (RAND_bytes(iv.data<unsigned char>(), Cast::ULong::toInt(iv.size())) == 0)
            throw CryptoException("IV generation failed");
        return encrypt(plain, iv);
    }

    [[nodiscard]]
    Cryptogram encrypt(
        const Buffer &plain,
        const Buffer &iv
    ) const {
        resetCipher(iv, 1);
        const int tagLength(EVP_CIPHER_CTX_get_tag_length(_cipherContext));
        const int bufferLength(Cast::ULong::toInt(plain.size() + tagLength));
        Buffer buffer(bufferLength);

        int length(0);
        if (EVP_EncryptUpdate(
                _cipherContext,
                buffer.data<unsigned char>(),
                &length,
                plain.data<unsigned char>(),
                Cast::ULong::toInt(plain.size())
            ) == 0)
            throw CryptoException::buildOpenSslError();

        int tailLength(0);
        if (EVP_EncryptFinal_ex(_cipherContext, buffer.data<unsigned char>(length), &tailLength) == 0)
            throw CryptoException::buildOpenSslError();

        if (tailLength != 0)
            throw CryptoException("Invalid tail length");
        if (length + tagLength != bufferLength)
            throw CryptoException("Invalid buffer length");

        std::array<OSSL_PARAM, 2> params{
            OSSL_PARAM_construct_octet_string(OSSL_CIPHER_PARAM_AEAD_TAG, buffer.data(length), tagLength),
            OSSL_PARAM_construct_end(),
        };
        if (EVP_CIPHER_CTX_get_params(_cipherContext, params.data()) == 0)
            throw CryptoException::buildOpenSslError();
        return Cryptogram(buffer, iv);
    }

    [[nodiscard]]
    Buffer decrypt(const Cryptogram &cryptogram) const {
        resetCipher(cryptogram.iv, 0);
        const int tagLength(EVP_CIPHER_CTX_get_tag_length(_cipherContext));
        const int bufferLength(Cast::ULong::toInt(cryptogram.payload.size() - tagLength));
        Buffer buffer(bufferLength);

        int length(0);
        if (EVP_DecryptUpdate(
                _cipherContext,
                buffer.data<unsigned char>(),
                &length,
                cryptogram.payload.data<unsigned char>(),
                bufferLength
            ) == 0)
            throw CryptoException::buildOpenSslError();

        Buffer tag(cryptogram.payload, length);
        const std::array<OSSL_PARAM, 2> params{
            OSSL_PARAM_construct_octet_string(OSSL_CIPHER_PARAM_AEAD_TAG, tag.data(), tagLength),
            OSSL_PARAM_construct_end(),
        };
        if (EVP_CIPHER_CTX_set_params(_cipherContext, params.data()) == 0)
            throw CryptoException::buildOpenSslError();

        if (EVP_DecryptFinal_ex(_cipherContext, buffer.data<unsigned char>(), &length) == 0)
            throw CryptoException::buildOpenSslError();
        if (length != 0)
            throw CryptoException("Invalid tail length");

        return buffer;
    }

  private:
    static EVP_CIPHER_CTX *init(const Aes256Key &key) {
        static const EVP_CIPHER *cipher = EVP_CIPHER_fetch(nullptr, "AES-256-GCM", nullptr);

        EVP_CIPHER_CTX *cipherContext(EVP_CIPHER_CTX_new());
        if (cipherContext == nullptr)
            throw CryptoException::buildOpenSslError();
        if (EVP_CipherInit_ex2(
                cipherContext, cipher, reinterpret_cast<const unsigned char *>(key.content.data()), nullptr, -1, nullptr
            ) == 0)
            throw CryptoException::buildOpenSslError();
        return cipherContext;
    }

    void resetCipher(
        const Buffer &iv,
        const int enc
    ) const {
        if (_ivSize != iv.size())
            throw CryptoException("Invalid IV length: expected {} but {}", _ivSize, iv.size());
        if (EVP_CipherInit_ex2(_cipherContext, nullptr, nullptr, iv.data<unsigned char>(), enc, nullptr) == 0)
            throw CryptoException::buildOpenSslError();
    }
};
}
}