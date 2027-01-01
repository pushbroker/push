module push.contract;

namespace push::contract::dbus {
DBusObjectMember::DBusObjectMember(
    std::string path,
    std::string interface,
    std::string name
) :
    path(std::move(path)),
    interface(std::move(interface)),
    name(std::move(name)) {
}

DBusObjectMember::DBusObjectMember(const DBusObjectMember &other) = default;

DBusObjectMember::DBusObjectMember(DBusObjectMember &&other) noexcept = default;

DBusObjectMember::~DBusObjectMember() = default;
}