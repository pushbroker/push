module;
#include <curl/curl.h>
export module push.broker:net.HttpException;

import std;
import push.common;

namespace push {
using exceptions::Exception;

namespace broker::net {
class HttpException : public Exception {
  public:
    explicit HttpException(std::string message) :
        Exception(std::move(message)) {
    }

    explicit HttpException(const CURLcode code) :
        HttpException(curl_easy_strerror(code)) {
    }

    template <typename... TArgs>
    explicit HttpException(
        const std::format_string<TArgs...> &message,
        TArgs &&...args
    ) :
        Exception(message, std::forward<TArgs>(args)...) {
    }
};
}
}