module;
#include <cstdlib>
#include <openssl/decoder.h>
#include <openssl/encoder.h>
#include <openssl/evp.h>
export module push.broker:crypto.x25519.X25519PrivateKey;
import :crypto.CryptoException;
import :crypto.x25519.X25519Key;

namespace push::broker::crypto::x25519 {
class X25519PrivateKey : public X25519Key {
    static constexpr int keySelection = EVP_PKEY_PRIVATE_KEY;
    static constexpr auto keyStorageFormat = "DER";

  public:
    explicit X25519PrivateKey(EVP_PKEY *pkey) :
        X25519Key(pkey) {
    }

    static X25519PrivateKey readFromFile(const std::filesystem::path &path) {
        const std::unique_ptr<BIO, decltype(&BIO_free)> bio(BIO_new_file(path.c_str(), "r"), BIO_free);
        if (!bio)
            throw CryptoException::buildOpenSslError();

        EVP_PKEY *pkey(nullptr);
        const std::unique_ptr<OSSL_DECODER_CTX, decltype(&OSSL_DECODER_CTX_free)> encoderContext(
            OSSL_DECODER_CTX_new_for_pkey(&pkey, keyStorageFormat, nullptr, nullptr, keySelection, nullptr, nullptr),
            OSSL_DECODER_CTX_free
        );
        if (!encoderContext)
            throw CryptoException::buildOpenSslError();

        if (OSSL_DECODER_from_bio(encoderContext.get(), bio.get()) != 1)
            throw CryptoException::buildOpenSslError();

        return X25519PrivateKey(pkey);
    }

    void writeToFile(const std::filesystem::path &path) const {
        const std::unique_ptr<BIO, decltype(&BIO_free)> bio(BIO_new_file(path.c_str(), "w"), BIO_free);
        if (!bio)
            throw CryptoException::buildOpenSslError();

        const std::unique_ptr<OSSL_ENCODER_CTX, decltype(&OSSL_ENCODER_CTX_free)> encoderContext(
            OSSL_ENCODER_CTX_new_for_pkey(getPKey(), keySelection, keyStorageFormat, nullptr, nullptr),
            OSSL_ENCODER_CTX_free
        );
        if (!encoderContext)
            throw CryptoException::buildOpenSslError();

        if (OSSL_ENCODER_to_bio(encoderContext.get(), bio.get()) != 1)
            throw CryptoException::buildOpenSslError();
    }
};
}