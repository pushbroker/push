export module push.contract:dbus.broker.SubscriptionsObject;
import :dbus.DBusObject;

namespace push::contract::dbus::broker {
export struct SubscriptionsObject : DBusObject {
    SubscriptionsObject(
        const std::string &path,
        std::string interface
    );

    [[nodiscard]]
    DBusMethodCall getSubscribeMethodCall() const;
};
}