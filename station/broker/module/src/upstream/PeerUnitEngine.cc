export module push.broker:upstream.PeerUnitEngine;
import :upstream.PeerClient;
import :upstream.PeerList;

import cppism.stc;

namespace push {
using cppism::stc::units::UnitEngine;

namespace broker::upstream {
export class PeerUnitEngine : public UnitEngine {
    PeerList _peerList;
    std::shared_ptr<PeerClient> _peerClient;
    std::chrono::utc_clock::time_point _peersUpdateTime;
    std::chrono::utc_clock::time_point _peersUpdateRetryTime;
    std::shared_ptr<Storage> _storage;
    std::shared_ptr<AppConfig> _appConfig;
    Logger _logger;

  public:
    PeerUnitEngine(
        std::shared_ptr<PeerClient> peerClient,
        std::shared_ptr<Storage> storage,
        std::shared_ptr<AppConfig> appConfig,
        Logger logger
    ) :
        _peerList(appConfig),
        _peerClient(std::move(peerClient)),
        _peersUpdateTime(std::chrono::utc_clock::time_point::min()),
        _peersUpdateRetryTime(std::chrono::utc_clock::time_point::min()),
        _storage(std::move(storage)),
        _appConfig(std::move(appConfig)),
        _logger(std::move(logger)) {
    }

    [[nodiscard]]
    bool tick() override {
        const std::chrono::utc_clock::time_point now(std::chrono::utc_clock::now());
        bool isCurrentPeerChanged(false);
        if ((now > _peersUpdateTime || _peerList.isEmpty()) && now > _peersUpdateRetryTime) {
            _peersUpdateRetryTime = now + _appConfig->getRetryTimeout();
            isCurrentPeerChanged = updatePeers();
        }

        if (isCurrentPeerChanged || !_peerClient->isConnected())
            reconnect();
        return false;
    }

    void close() override {
        UnitEngine::close();
        _peersUpdateRetryTime = std::chrono::utc_clock::time_point::max();
    }

  private:
    [[nodiscard]]
    bool updatePeers() {
        std::optional<Peer> current(std::nullopt);
        if (!_peerList.isEmpty())
            current = _peerList.front();
        try {
            _peerList.update(_logger);
        } catch (const HttpConnectionException &e) {
            _logger.warn(e.what());
            return false;
        }
        _peersUpdateTime = std::chrono::utc_clock::now() + _appConfig->getCacheTimeout();
        return !current.has_value() || current.value() != _peerList.front();
    }

    void reconnect() {
        while (!_peerList.isEmpty()) {
            const Peer peer(_peerList.front());
            try {
                _peerClient->connect(Peer(peer.address, peer.wsPort, peer.publicKey));
                _logger.info("Connected to peer {}:{}", peer.address, peer.wsPort);
                break;
            } catch (const HandshakeException &e) {
                _logger.warn("Connection to peer {}:{} failed: {}", peer.address, peer.wsPort, e.what());
                switch (e.getReason()) {
                    case HandshakeException::Reason::TryAgain:
                        continue;
                    case HandshakeException::Reason::Timeout:
                    case HandshakeException::Reason::InvalidErrorCode:
                    case HandshakeException::Reason::InvalidResponse:
                        _peerList.pop();
                        continue;
                    case HandshakeException::Reason::InvalidSession:
                        _storage->resetSession(_logger);
                        continue;
                }
                _logger.error("Unsupported handshake failure: {}", e.what());
                _peerList.pop();
            } catch (const HttpConnectionException &e) {
                _logger.warn("Error while connecting to websocket: {}", e.what());
                _peerList.pop();
            }
        }
    }
};
}
}