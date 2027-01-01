export module push.broker:net.HttpRequestContent;

import std;
import push.common;

namespace push::broker::net {
struct HttpRequestContent {
    std::string_view contentType;
    Buffer buffer;

    HttpRequestContent(
        const std::string_view contentType,
        Buffer buffer
    ) :
        contentType(contentType),
        buffer(std::move(buffer)) {
    }
};
}