export module push.contract:dbus.DBusSignal;
import :dbus.DBusObjectMember;

namespace push::contract::dbus {
export struct DBusSignal : public DBusObjectMember {
    DBusSignal(
        std::string path,
        std::string interface,
        std::string name
    );
};
}