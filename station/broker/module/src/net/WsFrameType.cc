module;
#include <curl/curl.h>
export module push.broker:net.WsFrameType;

import std;

namespace push::broker::net {
enum class WsFrameType : std::uint8_t {
    Text = CURLWS_TEXT,
    Binary = CURLWS_BINARY,
    Close = CURLWS_CLOSE,
    Ping = CURLWS_PING,
    Pong = CURLWS_PONG,
};
}