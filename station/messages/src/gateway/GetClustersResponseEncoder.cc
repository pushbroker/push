module;
#include "gateway.pb.h"
export module push.messages:gateway.GetClustersResponseEncoder;
import :MessageEncoder;
import :gateway.GetClustersResponse;

namespace push::messages::gateway {
export struct GetClustersResponseEncoder : public MessageEncoder {
    GetClustersResponseEncoder() = delete;

    static GetClustersResponse decode(const Buffer &buffer) {
        const schema::GetClustersResponse response(deserialize<schema::GetClustersResponse>(buffer));

        std::list<GetClustersResponse::Cluster> clusters;
        for (const schema::GetClustersResponse_Cluster &cluster : response.clusters()) {
            PublicKey publicKey(cluster.public_key().content());
            std::list<GetClustersResponse::Hub> hubs;
            for (const schema::GetClustersResponse_Cluster_Hub &hub : cluster.hubs()) {
                std::string address;
                for (std::size_t n(0); n < hub.ip_address().size(); ++n) {
                    if (n > 0)
                        address += '.';
                    address += std::to_string(hub.ip_address().at(n));
                }
                hubs.emplace_back(address, hub.ws_port());
            }
            clusters.emplace_back(std::move(publicKey), std::move(hubs));
        }
        return GetClustersResponse(std::move(clusters));
    }
};
}