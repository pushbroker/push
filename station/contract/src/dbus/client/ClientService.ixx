export module push.contract:dbus.client.ClientService;
import :dbus.DBusService;
import :dbus.client.NotificationsObject;

namespace push::contract::dbus::client {
export struct ClientService : DBusService {
    explicit ClientService(std::string busName);

    [[nodiscard]]
    NotificationsObject getNotificationsObject() const;
};
}