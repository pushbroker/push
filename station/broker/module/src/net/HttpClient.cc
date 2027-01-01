module;
#include <curl/curl.h>
export module push.broker:net.HttpClient;
import :net.HttpConnectionException;
import :net.HttpRequestContent;
import :net.HttpResponse;
import :net.HttpStatusCode;

import cppism.logging;

namespace push {
using cppism::logging::Logger;

namespace broker::net {
class HttpClient {
    static constexpr std::int64_t CONNECT_TIMEOUT_SECONDS = 5L;

    CURL *_curl;
    std::string _baseUrl;
    Logger _logger;

  public:
    HttpClient(
        std::string baseUrl,
        Logger logger
    ) :
        _curl(curl_easy_init()),
        _baseUrl(std::move(baseUrl)),
        _logger(std::move(logger)) {
    }

    HttpClient(const HttpClient &) = delete;

    HttpClient(const HttpClient &&) = delete;

    HttpClient &operator=(const HttpClient &) = delete;

    HttpClient &operator=(const HttpClient &&) = delete;

    virtual ~HttpClient() {
        curl_easy_cleanup(_curl);
    }

    [[nodiscard]]
    HttpResponse sendGet(const std::string_view path) const {
        static constexpr std::string_view httpMethod("GET");
        static constexpr std::optional<std::string> apiToken(std::nullopt);
        static constexpr std::optional<HttpRequestContent> content(std::nullopt);
        return performRequest(httpMethod, path, apiToken, content);
    }

    [[nodiscard]]
    HttpResponse sendPost(
        const std::string_view path,
        const std::optional<std::string> &apiToken,
        Buffer body
    ) const {
        static constexpr std::string_view httpMethod("POST");
        return performContentRequest(httpMethod, path, apiToken, std::move(body));
    }

    [[nodiscard]]
    HttpResponse sendPut(
        const std::string_view path,
        const std::string &apiToken,
        Buffer body
    ) const {
        static constexpr std::string_view httpMethod("PUT");
        return performContentRequest(httpMethod, path, apiToken, std::move(body));
    }

    [[nodiscard]]
    HttpResponse sendDelete(
        const std::string_view path,
        const std::optional<std::string> &apiToken
    ) const {
        static constexpr std::string httpMethod("DELETE");
        static constexpr std::optional<HttpRequestContent> content(std::nullopt);
        return performRequest(httpMethod, path, apiToken, content);
    }

  private:
    [[nodiscard]]
    HttpResponse performContentRequest(
        const std::string_view httpMethod,
        const std::string_view path,
        const std::optional<std::string> &apiToken,
        Buffer buffer
    ) const {
        static constexpr std::string_view contentType("application/protobuf; charset=utf-8");
        const HttpRequestContent content(contentType, std::move(buffer));
        return performRequest(httpMethod, path, apiToken, content);
    }

    [[nodiscard]]
    HttpResponse performRequest(
        const std::string_view httpMethod,
        const std::string_view path,
        const std::optional<std::string> &apiToken,
        const std::optional<HttpRequestContent> &content
    ) const {
        curl_easy_reset(_curl);
        curl_easy_setopt(_curl, CURLOPT_CONNECTTIMEOUT, CONNECT_TIMEOUT_SECONDS);

        Buffer buffer;
        curl_easy_setopt(_curl, CURLOPT_WRITEDATA, &buffer);
        curl_easy_setopt(_curl, CURLOPT_WRITEFUNCTION, writeDataCallback);

        curl_easy_setopt(_curl, CURLOPT_CUSTOMREQUEST, httpMethod.data());
        const std::string url(std::format("{}/{}", _baseUrl, path));
        curl_easy_setopt(_curl, CURLOPT_URL, url.c_str());

        curl_slist *headers(nullptr);
        if (apiToken.has_value()) {
            const std::string authorizationHeader("Authorization: Bearer " + apiToken.value());
            headers = curl_slist_append(headers, authorizationHeader.c_str());
        }

        if (content.has_value()) {
            const std::string contentTypeHeader(std::format("Content-Type: {}", content->contentType));
            headers = curl_slist_append(headers, contentTypeHeader.c_str());
            curl_easy_setopt(_curl, CURLOPT_POSTFIELDS, content->buffer.data());
            curl_easy_setopt(_curl, CURLOPT_POSTFIELDSIZE, content->buffer.size());
        }

        headers = curl_slist_append(headers, "Accept: application/protobuf");
        curl_easy_setopt(_curl, CURLOPT_HTTPHEADER, headers);

        const CURLcode result(curl_easy_perform(_curl));
        curl_slist_free_all(headers);
        switch (result) {
            case CURLE_OK: {
                std::int64_t httpStatusCode(0);
                curl_easy_getinfo(_curl, CURLINFO_RESPONSE_CODE, &httpStatusCode);
                std::optional<HttpStatusCode> statusCode(
                    Cast::toEnum<HttpStatusCode>(Cast::Long::toUShort(httpStatusCode))
                );
                if (!statusCode.has_value()) {
                    _logger.error("Http status {} not recognized", httpStatusCode);
                    statusCode = HttpStatusCode::IamTeapot;
                }
                return HttpResponse(statusCode.value(), buffer);
            }
            case CURLE_COULDNT_CONNECT:
                throw HttpConnectionException(result);
            default:
                throw HttpException(result);
        }
    }

    static std::size_t writeDataCallback(
        const char *data,
        const size_t mSize,
        const size_t mNum,
        Buffer *buffer
    ) {
        const std::size_t dataSize(mSize * mNum);
        const std::size_t offset(buffer->size());
        buffer->resize(offset + dataSize);
        std::memcpy(buffer->data(offset), data, dataSize);
        return dataSize;
    }
};
}
}