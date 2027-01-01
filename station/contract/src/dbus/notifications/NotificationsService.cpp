module push.contract;

namespace push::contract::dbus::notifications {
NotificationsService::NotificationsService() :
    DBusService("org.freedesktop.Notifications", "/org/freedesktop/Notifications", "org.freedesktop.Notifications") {
}

DBusMethodCall NotificationsService::getNotifyMethodCall() const {
    return DBusMethodCall(path, interface, "Notify");
}

DBusSignal NotificationsService::getActionInvokedSignal() const {
    return DBusSignal(path, interface, "ActionInvoked");
}

DBusSignal NotificationsService::getActivationTokenSignal() const {
    return DBusSignal(path, interface, "ActivationToken");
}

DBusSignal NotificationsService::getNotificationClosedSignal() const {
    return DBusSignal(path, interface, "NotificationClosed");
}
}