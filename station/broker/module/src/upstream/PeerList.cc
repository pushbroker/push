export module push.broker:upstream.PeerList;
import :AppConfig;
import :upstream.GatewayClient;
import :upstream.Peer;

import cppism.logging;

namespace push {
using cppism::logging::Logger;

namespace broker {
using broker::AppConfig;

namespace upstream {
class PeerList {
    struct Hub {
        std::string address;
        std::uint16_t wsPort;

        Hub(std::string address,
            const std::uint16_t wsPort) :
            address(std::move(address)),
            wsPort(wsPort) {
        }
    };

    struct Cluster {
        X25519PublicKey publicKey;
        std::queue<Hub> hubs;

        Cluster(
            X25519PublicKey publicKey,
            std::queue<Hub> hubs
        ) :
            publicKey(std::move(publicKey)),
            hubs(std::move(hubs)) {
        }
    };

    std::queue<Cluster> _clusters;
    std::shared_ptr<AppConfig> _appConfig;

  public:
    explicit PeerList(std::shared_ptr<AppConfig> appConfig) :
        _clusters(),
        _appConfig(std::move(appConfig)) {
    }

    [[nodiscard]]
    bool isEmpty() const {
        return _clusters.empty();
    }

    [[nodiscard]]
    Peer front() const {
        const Cluster &cluster(_clusters.front());
        const Hub &hub(cluster.hubs.front());
        return Peer(hub.address, hub.wsPort, cluster.publicKey);
    }

    void pop() {
        _clusters.front().hubs.pop();
        if (_clusters.front().hubs.empty())
            _clusters.pop();
    }

    void update(const Logger &logger) {
        const GetClustersResponse response(GatewayClient(_appConfig->getServerUrl(), logger).getClusters());
        std::queue<Cluster> clusters;
        std::string messageBuilder;
        for (const auto &cluster : response.clusters) {
            if (!messageBuilder.empty())
                messageBuilder += ", ";
            messageBuilder += '[';
            X25519PublicKey key(cluster.publicKey.content);
            std::queue<Hub> hubs;
            for (const auto &hub : cluster.hubs) {
                if (!hubs.empty())
                    messageBuilder += ", ";
                hubs.emplace(hub.address, hub.wsPort);
                messageBuilder += std::format("{}:{}", hub.address, hub.wsPort);
            }
            messageBuilder += ']';
            clusters.emplace(key, std::move(hubs));
        }
        _clusters.swap(clusters);
        logger.info("Peers list updated: {}", messageBuilder);
    }
};
}
}
}