module push.contract;

namespace push::contract::dbus {
DBusSignal::DBusSignal(
    std::string path,
    std::string interface,
    std::string name
) :
    DBusObjectMember(std::move(path), std::move(interface), std::move(name)) {
}
}