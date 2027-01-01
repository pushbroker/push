export module push.contract:dbus.core.LocalObject;
import :dbus.DBusObject;

namespace push::contract::dbus::core {
export struct LocalObject : DBusObject {
    LocalObject(
        const std::string &path,
        std::string interface
    );

    [[nodiscard]]
    DBusSignal getDisconnectedSignal() const;
};
}