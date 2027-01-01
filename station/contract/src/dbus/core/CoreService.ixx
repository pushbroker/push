export module push.contract:dbus.core.CoreService;
import :dbus.DBusService;
import :dbus.core.LocalObject;

namespace push::contract::dbus::core {
export struct CoreService : DBusService {
    CoreService();

    [[nodiscard]]
    LocalObject getLocalObject() const;

    [[nodiscard]]
    DBusMethodCall getNameOwnerMethodCall() const;

    [[nodiscard]]
    DBusSignal getNameAcquiredSignal() const;

    [[nodiscard]]
    DBusSignal getNameOwnerChangedSignal() const;
};
}