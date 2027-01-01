module push.contract;

namespace push::contract::dbus::core {
LocalObject::LocalObject(
    const std::string &path,
    std::string interface
) :
    DBusObject(path + "/Local", std::move(interface)) {
}

DBusSignal LocalObject::getDisconnectedSignal() const {
    return DBusSignal(path, interface, "Disconnected");
}
}