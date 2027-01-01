export module push.contract:dbus.DBusObjectMember;

import std;

namespace push::contract::dbus {
export struct DBusObjectMember {
    const std::string path;
    const std::string interface;
    const std::string name;

    DBusObjectMember(
        std::string path,
        std::string interface,
        std::string name
    );

    DBusObjectMember(const DBusObjectMember &other);

    DBusObjectMember(DBusObjectMember &&other) noexcept;

    DBusObjectMember &operator=(const DBusObjectMember &other) = delete;

    DBusObjectMember &operator=(DBusObjectMember &&other) noexcept = delete;

    std::strong_ordering operator<=>(const DBusObjectMember &) const = default;

    ~DBusObjectMember();
};
}