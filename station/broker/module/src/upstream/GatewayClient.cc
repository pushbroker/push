export module push.broker:upstream.GatewayClient;
import :crypto.x25519.X25519PublicKey;
import :net.HttpClient;

import push.messages;

namespace push {
using messages::PublicKey;
using messages::gateway::CreateDeliveryRequest;
using messages::gateway::CreateDeliveryRequestEncoder;
using messages::gateway::CreateSessionRequest;
using messages::gateway::CreateSessionRequestEncoder;
using messages::gateway::CreateSessionResponse;
using messages::gateway::CreateSessionResponseEncoder;
using messages::gateway::GetClustersResponse;
using messages::gateway::GetClustersResponseEncoder;

namespace broker {
using crypto::x25519::X25519PublicKey;
using net::HttpClient;
using net::HttpException;
using net::HttpResponse;
using net::HttpStatusCode;

namespace upstream {
class GatewayClient {
    HttpClient _httpClient;

  public:
    explicit GatewayClient(
        std::string baseUrl,
        Logger logger
    ) :
        _httpClient(std::move(baseUrl), std::move(logger)) {
    }

    [[nodiscard]]
    GetClustersResponse getClusters() const {
        HttpResponse response(_httpClient.sendGet("clusters"));
        verifyStatus(response, HttpStatusCode::Ok);
        return GetClustersResponseEncoder::decode(response.content);
    }

    [[nodiscard]]
    CreateSessionResponse createSession(const X25519PublicKey &key) const {
        const CreateSessionRequest request(PublicKey(key.getContent()));
        const Buffer body(CreateSessionRequestEncoder::encode(request));
        HttpResponse response(_httpClient.sendPost("sessions", std::nullopt, body));
        verifyStatus(response, HttpStatusCode::Created);
        return CreateSessionResponseEncoder::decode(response.content);
    }

    void createDelivery(
        const std::string &apiToken,
        const Uuid &messageId,
        const bool isHandled
    ) const {
        const CreateDeliveryRequest::DeliveryStatus status(
            isHandled ? CreateDeliveryRequest::DeliveryStatus::Success : CreateDeliveryRequest::DeliveryStatus::Error
        );
        const CreateDeliveryRequest request(messageId, status);
        const Buffer body(CreateDeliveryRequestEncoder::encode(request));
        const HttpResponse response(_httpClient.sendPost("sessions/deliveries", apiToken, body));
        verifyStatus(response, HttpStatusCode::Created);
    }

  private:
    static void verifyStatus(
        const HttpResponse &response,
        const HttpStatusCode expectedStatus
    ) {
        if (response.statusCode != expectedStatus)
            throw HttpException("Http status {} not expected", response.statusCode);
    }
};
}
}
}