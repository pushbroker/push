module push.contract;

namespace push::contract::dbus::core {
CoreService::CoreService() :
    DBusService("org.freedesktop.DBus", "/org/freedesktop/DBus", "org.freedesktop.DBus") {
}

LocalObject CoreService::getLocalObject() const {
    return LocalObject(path, interface);
}

DBusMethodCall CoreService::getNameOwnerMethodCall() const {
    return DBusMethodCall(path, interface, "GetNameOwner");
}

DBusSignal CoreService::getNameAcquiredSignal() const {
    return DBusSignal(path, interface, "NameAcquired");
}

DBusSignal CoreService::getNameOwnerChangedSignal() const {
    return DBusSignal(path, interface, "NameOwnerChanged");
}
}