export module push.contract:dbus.broker.BrokerService;
import :dbus.DBusService;
import :dbus.broker.SubscriptionsObject;

namespace push::contract::dbus::broker {
export struct BrokerService : DBusService {
    BrokerService();

    explicit BrokerService(const std::string_view &busNameSuffix);

    [[nodiscard]]
    SubscriptionsObject getSubscriptionsObject() const;

    [[nodiscard]]
    DBusMethodCall getStatusMethodCall() const;

    [[nodiscard]]
    DBusSignal getOnlineSignal() const;
};
}