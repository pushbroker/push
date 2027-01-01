export module push.client:PushClient;
import :Subscription;

import cppism.logging;
import push.contract;
import push.dbus;

namespace push {
using cppism::logging::Logger;

using contract::dbus::broker::BrokerService;
using dbus::DBusClient;
using dbus::DBusConstants;

namespace client {
export class PushClient {
    const std::shared_ptr<DBusClient> _dbusClient;

  public:
    PushClient(
        BrokerService brokerService,
        std::shared_ptr<Subscription> subscription,
        const Logger &logger
    );

    [[nodiscard]]
    bool dispatch(const std::chrono::milliseconds &timeout = DBusConstants::defaultTimeout) const;

    void close() const;
};
}
}