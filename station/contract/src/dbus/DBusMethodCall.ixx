export module push.contract:dbus.DBusMethodCall;
import :dbus.DBusObjectMember;

namespace push::contract::dbus {
export struct DBusMethodCall : public DBusObjectMember {
    DBusMethodCall(
        std::string path,
        std::string interface,
        std::string name
    );
};
}