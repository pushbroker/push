export module push.broker:upstream.PeerClient;
import :upstream.PeerConnection;

import push.messages;

namespace push {
using messages::hub::HubClientSessionLinkMessage;
using messages::hub::HubServerSessionLinkMessage;
using messages::session::SessionClientMessage;
using messages::session::SessionClientMessageEncoder;
using messages::session::SessionServerMessage;
using messages::session::SessionServerMessageEncoder;

namespace broker {
using net::HttpConnectionException;

namespace upstream {
export class PeerClient {
    std::optional<PeerConnection> _connection;
    std::shared_ptr<Storage> _storage;
    std::shared_ptr<AppConfig> _appConfig;

  public:
    PeerClient(
        std::shared_ptr<Storage> storage,
        std::shared_ptr<AppConfig> appConfig
    ) :
        _connection(std::nullopt),
        _storage(std::move(storage)),
        _appConfig(std::move(appConfig)) {
    }

    [[nodiscard]]
    bool isConnected() const {
        return _connection.has_value();
    }

    [[nodiscard]]
    std::optional<int> getSocketDescriptor() const {
        if (_connection.has_value()) {
            return _connection.value().hubClient.getSocketDescriptor();
        }
        return std::nullopt;
    }

    void connect(const Peer &peer) {
        _connection = std::make_optional<PeerConnection>(peer, _storage, _appConfig);
    }

    [[nodiscard]]
    std::shared_ptr<SessionServerMessage> receive(const Logger &logger) {
        const PeerConnection &connection(getConnection());
        std::shared_ptr<HubServerMessage> hubServerMessage(nullptr);
        try {
            if (!connection.hubClient.tryReceive(hubServerMessage))
                return nullptr;
        } catch (const HttpConnectionException &e) {
            logger.info("Websocket connection lost: {}", e.what());
            _connection.reset();
            return nullptr;
        }
        if (const std::shared_ptr<HubServerSessionLinkMessage> hubServerSessionLinkMessage(
                std::dynamic_pointer_cast<HubServerSessionLinkMessage>(hubServerMessage)
            );
            hubServerMessage != nullptr) {
            logger.info("Message received {}", hubServerSessionLinkMessage->track);
            const Buffer buffer(connection.cipher.decrypt(hubServerSessionLinkMessage->cryptogram));
            return SessionServerMessageEncoder::decode(buffer);
        }
        logger.warn("Unexpected message received");
        return nullptr;
    }

    void send(const std::shared_ptr<SessionClientMessage> &message) {
        send(Uuid::generateV7(), message);
    }

    void send(
        const Uuid &track,
        const std::shared_ptr<SessionClientMessage> &message
    ) {
        const PeerConnection &connection(getConnection());
        const Buffer buffer(SessionClientMessageEncoder::encode(message));
        const std::shared_ptr<HubClientSessionLinkMessage> hubClientSessionLinkMessage(
            std::make_shared<HubClientSessionLinkMessage>(track, connection.cipher.encrypt(buffer))
        );
        try {
            connection.hubClient.send(hubClientSessionLinkMessage);
        } catch (const HttpException &) {
            _connection.reset();
            throw;
        }
    }

  private:
    [[nodiscard]]
    const PeerConnection &getConnection() const {
        if (!_connection.has_value())
            throw HttpConnectionException("Websocket disconnected");
        return _connection.value();
    }
};
}
}
}