export module push.contract:dbus.DBusService;
import :dbus.DBusObject;

namespace push::contract::dbus {
export struct DBusService : public DBusObject {
    const std::string busName;

    DBusService(
        std::string busName,
        std::string path,
        std::string interface
    );
};
}