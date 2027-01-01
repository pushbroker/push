module push.contract;

namespace push::contract::dbus {
DBusService::DBusService(
    std::string busName,
    std::string path,
    std::string interface
) :
    DBusObject(std::move(path), std::move(interface)),
    busName(std::move(busName)) {
}
}