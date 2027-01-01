module;
#include <curl/curl.h>
export module push.broker:net.HttpConnectionException;
import :net.HttpException;

namespace push::broker::net {
export class HttpConnectionException : public HttpException {
  public:
    explicit HttpConnectionException(std::string message) :
        HttpException(std::move(message)) {
    }

    explicit HttpConnectionException(const CURLcode code) :
        HttpException(code) {
    }
};
}