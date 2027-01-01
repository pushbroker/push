export module push.broker:storage.SessionStorage;
import :crypto.x25519.X25519KeyPair;
import :storage.Files;
import :upstream.GatewayClient;

namespace push::broker {
using crypto::x25519::X25519KeyPair;
using upstream::GatewayClient;

namespace storage {
class SessionStorage {
    SessionConfig _sessionConfig;
    std::shared_ptr<AppConfig> _appConfig;
    std::optional<std::string> _sessionId;

  public:
    SessionStorage(
        const std::shared_ptr<AppConfig> &appConfig,
        const Logger &logger
    ) :
        _sessionConfig(Files::readSessionConfig(appConfig->getStorage())),
        _appConfig(appConfig) {
        if (!_sessionConfig.sessionId.has_value())
            reset(logger);
    }

    [[nodiscard]]
    Uuid getSessionId() const {
        return _sessionConfig.sessionId.value();
    }

    [[nodiscard]]
    X25519PrivateKey getPrivateKey() const {
        return Files::readPrivateKey(_appConfig->getStorage());
    }

    void reset(const Logger &logger) {
        const AppConfig::Storage storage(_appConfig->getStorage());
        const GatewayClient gatewayClient(_appConfig->getServerUrl(), logger);
        const X25519KeyPair keyPair(X25519KeyPair::generate());
        const CreateSessionResponse response(gatewayClient.createSession(keyPair.getPublicKey()));
        Files::writePrivateKey(keyPair.getPrivateKey(), storage);
        _sessionConfig.sessionId.emplace(response.sessionId);
        Files::writeSessionConfig(_sessionConfig, storage);
    }
};
}
}