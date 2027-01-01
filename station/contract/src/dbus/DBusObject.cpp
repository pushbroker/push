module push.contract;

namespace push::contract::dbus {
DBusObject::DBusObject(
    std::string path,
    std::string interface
) :
    path(std::move(path)),
    interface(std::move(interface)) {
}

DBusObject::DBusObject(const DBusObject &other) = default;

DBusObject::DBusObject(DBusObject &&other) noexcept = default;

DBusObject::~DBusObject() = default;
}