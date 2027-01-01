export module push.contract:dbus.DBusObject;
import :dbus.DBusMethodCall;
import :dbus.DBusSignal;

namespace push::contract::dbus {
export struct DBusObject {
    const std::string path;
    const std::string interface;

    DBusObject(
        std::string path,
        std::string interface
    );

    DBusObject(const DBusObject &other);

    DBusObject(DBusObject &&other) noexcept;

    DBusObject &operator=(const DBusObject &other) = delete;

    DBusObject &operator=(DBusObject &&other) noexcept = delete;

    ~DBusObject();
};
}