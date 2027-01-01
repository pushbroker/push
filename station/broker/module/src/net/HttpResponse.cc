export module push.broker:net.HttpResponse;
import :net.HttpStatusCode;

import push.common;

namespace push::broker::net {
struct HttpResponse {
    HttpStatusCode statusCode;
    Buffer content;

    HttpResponse(
        const HttpStatusCode statusCode,
        Buffer content
    ) :
        statusCode(statusCode),
        content(std::move(content)) {
    }
};
}