module;
#include <openssl/err.h>
export module push.broker:crypto.CryptoException;

import std;
import push.common;

namespace push {
using exceptions::Exception;

namespace broker::crypto {
class CryptoException : public Exception {
  public:
    explicit CryptoException(std::string message) :
        Exception(std::move(message)) {
    }

    template <typename... TArgs>
    explicit CryptoException(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        Exception(message, std::forward<TArgs>(args)...) {
    }

    static CryptoException buildOpenSslError() {
        static constexpr std::size_t maxErrorLength(256);
        Buffer buffer(maxErrorLength);
        std::string builder;
        while (const std::uint64_t error = ERR_get_error()) {
            builder.reserve(maxErrorLength + 2);
            if (!builder.empty())
                builder += "; ";
            ERR_error_string_n(error, buffer.data<char>(), buffer.size());
            builder += buffer.data<char>();
        }
        return CryptoException(std::move(builder));
    }
};
}
}