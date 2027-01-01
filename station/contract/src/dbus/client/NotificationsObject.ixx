export module push.contract:dbus.client.NotificationsObject;
import :dbus.DBusObject;

namespace push::contract::dbus::client {
export struct NotificationsObject : DBusObject {
    NotificationsObject(
        const std::string &path,
        std::string interface
    );

    [[nodiscard]]
    DBusMethodCall getDataMethodCall() const;

    [[nodiscard]]
    DBusMethodCall getToastMethodCall() const;

    [[nodiscard]]
    DBusMethodCall getActionMethodCall() const;
};
}