module push.client;

using push::dbus::messages::arguments::DBusStringArgument;

namespace push::client::handlers {
SubscribeReplyMessageHandler::SubscribeReplyMessageHandler(
    std::shared_ptr<Subscription> subscription,
    std::shared_ptr<DBusClient> dbusClient,
    Logger logger
) :
    SessionReplyMessageHandler(subscription, std::move(dbusClient)),
    _subscription(std::move(subscription)),
    _logger(std::move(logger)) {
}

void SubscribeReplyMessageHandler::onReturn(const DBusMethodReturnMessage &message) {
    std::shared_ptr<DBusStringArgument> instance(nullptr);
    message.getArguments(_logger, instance);
    _subscription->onConnected(instance->value);
}
}