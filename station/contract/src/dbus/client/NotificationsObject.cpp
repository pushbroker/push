module push.contract;

namespace push::contract::dbus::client {
NotificationsObject::NotificationsObject(
    const std::string &path,
    std::string interface
) :
    DBusObject(path + "/Notifications", std::move(interface)) {
}

DBusMethodCall NotificationsObject::getDataMethodCall() const {
    return DBusMethodCall(path, interface, "Data");
}

DBusMethodCall NotificationsObject::getToastMethodCall() const {
    return DBusMethodCall(path, interface, "Toast");
}

DBusMethodCall NotificationsObject::getActionMethodCall() const {
    return DBusMethodCall(path, interface, "Action");
}
}