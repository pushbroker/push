export module push.client:DBusCallGuard;

import std;
import cppism.logging;
import push.dbus;

namespace push {
using cppism::logging::Logger;

using dbus::messages::DBusMessageBase;

namespace client {
class DBusCallGuard {
    std::string _brokerBusName;
    Logger _logger;
    std::optional<std::string> _brokerAddress;

  public:
    DBusCallGuard(
        std::string brokerBusName,
        Logger logger
    );

    [[nodiscard]]
    bool isFromBroker(const DBusMessageBase &message) const;

    void setBrokerAddress(std::string_view address);

    void onNameAcquired(
        std::string_view name,
        std::string_view address
    );

    void onNameLost(std::string_view name);
};
}
}