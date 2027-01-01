export module push.messages:gateway.GetClustersResponse;
import :PublicKey;

namespace push::messages::gateway {
export struct GetClustersResponse {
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
        PublicKey publicKey;
        std::list<Hub> hubs;

        Cluster(
            PublicKey publicKey,
            std::list<Hub> hubs
        ) :
            publicKey(std::move(publicKey)),
            hubs(std::move(hubs)) {
        }
    };

    std::list<Cluster> clusters;

    explicit GetClustersResponse(std::list<Cluster> clusters) :
        clusters(std::move(clusters)) {
    }
};
}