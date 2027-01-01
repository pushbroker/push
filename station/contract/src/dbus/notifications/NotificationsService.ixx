export module push.contract:dbus.notifications.NotificationsService;
import :dbus.DBusService;
import :dbus.DBusSignal;

namespace push::contract::dbus::notifications {
export struct NotificationsService : DBusService {
    NotificationsService();

    [[nodiscard]]
    DBusMethodCall getNotifyMethodCall() const;

    [[nodiscard]]
    DBusSignal getActionInvokedSignal() const;

    [[nodiscard]]
    DBusSignal getActivationTokenSignal() const;

    [[nodiscard]]
    DBusSignal getNotificationClosedSignal() const;
};
}