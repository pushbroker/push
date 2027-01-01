module push.contract;

namespace push::contract::dbus::client {
ClientService::ClientService(std::string busName) :
    DBusService(std::move(busName), "/client/broker/push", "client.broker.push") {
}

NotificationsObject ClientService::getNotificationsObject() const {
    return NotificationsObject(path, interface);
}
}