module push.contract;

namespace push::contract::dbus::broker {
SubscriptionsObject::SubscriptionsObject(
    const std::string &path,
    std::string interface
) :
    DBusObject(path + "/Subscriptions", std::move(interface)) {
}

DBusMethodCall SubscriptionsObject::getSubscribeMethodCall() const {
    return DBusMethodCall(path, interface, "Subscribe");
}
}