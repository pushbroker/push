module;
#include <cstdlib>
#include <openssl/evp.h>
export module push.broker:crypto.Base64;
import :crypto.CryptoException;

namespace push::broker::crypto {
class Base64 {
  public:
    Base64() = delete;

    static Buffer encode(const Buffer &content) {
        const std::unique_ptr<BIO, decltype(&BIO_free)> base64Bio(BIO_new(BIO_f_base64()), BIO_free);
        BIO_set_flags(base64Bio.get(), BIO_FLAGS_BASE64_NO_NL);

        const std::unique_ptr<BIO, decltype(&BIO_free)> sinkBio(BIO_new(BIO_s_mem()), BIO_free);
        BIO_push(base64Bio.get(), sinkBio.get());

        BIO_write(base64Bio.get(), content.data(), Cast::ULong::toInt(content.size()));
        if (BIO_flush(base64Bio.get()) != 1)
            throw CryptoException::buildOpenSslError();

        const char *encoded(nullptr);
        const std::size_t encodedLength(BIO_get_mem_data(sinkBio.get(), &encoded));
        return Buffer(std::string_view(encoded, encodedLength));
    }

    static Buffer decode(const Buffer &content) {
        Buffer decoded(getDecodedLength(content.asStringView()));
        const std::unique_ptr<BIO, decltype(&BIO_free)> base64(BIO_new(BIO_f_base64()), BIO_free);
        BIO_set_flags(base64.get(), BIO_FLAGS_BASE64_NO_NL);

        const std::unique_ptr<BIO, decltype(&BIO_free)> bio(
            BIO_new_mem_buf(content.data(), Cast::ULong::toInt(content.size())), BIO_free
        );
        BIO_push(base64.get(), bio.get());

        const int decodedSizeInt(Cast::ULong::toInt(decoded.size()));
        if (BIO_read(base64.get(), decoded.data(), decodedSizeInt) != decodedSizeInt)
            throw CryptoException::buildOpenSslError();
        return decoded;
    }

  private:
    static std::size_t getDecodedLength(const std::string_view encoded) {
        std::size_t length(encoded.length() * 3 / 4);
        for (auto it = encoded.rbegin(); it != encoded.rend() && *it == '='; ++it)
            length--;
        return length;
    }
};
}