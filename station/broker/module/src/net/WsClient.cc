module;
#include <curl/curl.h>
export module push.broker:net.WsClient;
import :net.HttpConnectionException;
import :net.WsFrame;

namespace push {
using exceptions::NotImplementedException;

namespace broker::net {
class WsClient {
    static constexpr std::size_t BUFFER_SIZE = 256;

    CURL *_curl;

  public:
    WsClient(
        const std::string_view address,
        const std::uint16_t port
    ) :
        _curl(check(curl_easy_init())) {
        const std::string url(std::format("ws://{}:{}/", address, port));
        curl_easy_setopt(_curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(_curl, CURLOPT_CONNECT_ONLY, 2L);
        curl_easy_setopt(_curl, CURLOPT_WS_OPTIONS, CURLWS_NOAUTOPONG);

        const CURLcode result(curl_easy_perform(_curl));
        if (result == CURLE_OK)
            return;
        curl_easy_cleanup(_curl);
        switch (result) {
            case CURLE_COULDNT_CONNECT:
                throw HttpConnectionException(result);
            default:
                throw HttpException(result);
        }
    }

    WsClient(const WsClient &other) :
        _curl(check(curl_easy_duphandle(other._curl))) {
    }

    WsClient(WsClient &&other) noexcept :
        _curl(other._curl) {
        other._curl = nullptr;
    }

    WsClient &operator=(const WsClient &other) {
        if (this != &other) {
            curl_easy_cleanup(_curl);
            _curl = check(curl_easy_duphandle(other._curl));
        }
        return *this;
    }

    WsClient &operator=(WsClient &&other) noexcept {
        if (this != &other) {
            curl_easy_cleanup(_curl);
            _curl = other._curl;
            other._curl = nullptr;
        }
        return *this;
    }

    ~WsClient() {
        curl_easy_cleanup(_curl);
    }

    [[nodiscard]]
    int getSocketDescriptor() const {
        curl_socket_t socketDescriptor(0);
        const CURLcode curlCode(curl_easy_getinfo(_curl, CURLINFO_ACTIVESOCKET, &socketDescriptor));
        if (curlCode == CURLE_OK && socketDescriptor != CURL_SOCKET_BAD) {
            return socketDescriptor;
        }
        throw HttpException(curlCode);
    }

    [[nodiscard]]
    std::optional<WsFrame> receive() const {
        std::size_t bytesReceived(0);
        Buffer buffer(BUFFER_SIZE);
        const curl_ws_frame *wsFrame(nullptr);
        const CURLcode result(curl_ws_recv(_curl, buffer.data(), buffer.size(), &bytesReceived, &wsFrame));
        buffer.resize(bytesReceived);
        switch (result) {
            case CURLE_AGAIN:
                return std::nullopt;
            case CURLE_OK: {
                const std::optional<WsFrameType> frameType(Cast::toEnum<WsFrameType>(wsFrame->flags));
                if (!frameType.has_value())
                    throw NotImplementedException("Ws frame {} support is not implemented", wsFrame->flags);
                return std::make_optional<WsFrame>(frameType.value(), buffer);
            }
            case CURLE_GOT_NOTHING:
                throw HttpConnectionException("WebSocket connection closed");
            default:
                throw HttpException(result);
        }
    }

    void send(const WsFrame &frame) const {
        std::uint32_t flags(std::to_underlying(frame.frameType));
        std::size_t bytesSent(0);
        while (bytesSent < frame.content.size()) {
            const std::size_t bytesLeft(frame.content.size() - bytesSent);
            std::size_t sent(0);
            const CURLcode result(curl_ws_send(_curl, frame.content.data(bytesSent), bytesLeft, &sent, 0, flags));
            switch (result) {
                case CURLE_OK:
                    bytesSent += sent;
                    flags |= CURLWS_CONT;
                    break;
                default:
                    throw HttpException(result);
            }
        }
    }

  private:
    static CURL *check(CURL *handle) {
        if (handle == nullptr)
            throw HttpException("CURL handle init failed");
        return handle;
    }
};
}
}