module push.contract;

namespace push::contract::dbus::broker {
BrokerService::BrokerService() :
    BrokerService("") {
}

BrokerService::BrokerService(const std::string_view &busNameSuffix) :
    DBusService(
        busNameSuffix.empty() ? "broker.push" : std::format("broker.push.{}", busNameSuffix), "/broker/push",
        "broker.push"
    ) {
}

SubscriptionsObject BrokerService::getSubscriptionsObject() const {
    return SubscriptionsObject(path, interface);
}

DBusMethodCall BrokerService::getStatusMethodCall() const {
    return DBusMethodCall(path, interface, "GetStatus");
}

DBusSignal BrokerService::getOnlineSignal() const {
    return DBusSignal(path, interface, "Online");
}
}