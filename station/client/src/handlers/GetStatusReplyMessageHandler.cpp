module push.client;

namespace push {
using dbus::messages::arguments::DBusStringArgument;

namespace client::handlers {
GetStatusReplyMessageHandler::GetStatusReplyMessageHandler(
    std::shared_ptr<Subscription> subscription,
    BrokerService brokerService,
    std::shared_ptr<DBusClient> dbusClient,
    std::shared_ptr<SubscribeReplyMessageHandler> subscribeReplyMessageHandler,
    Logger logger
) :
    SessionReplyMessageHandler(subscription, dbusClient),
    _subscription(std::move(subscription)),
    _brokerService(std::move(brokerService)),
    _dbusClient(std::move(dbusClient)),
    _subscribeReplyMessageHandler(std::move(subscribeReplyMessageHandler)),
    _logger(std::move(logger)) {
}

void GetStatusReplyMessageHandler::onReturn(const DBusMethodReturnMessage &message) {
    std::shared_ptr<DBusStringArgument> session(nullptr);
    message.getArguments(_logger, session);
    _subscription->onOnline(session->value);
    BrokerApi(_brokerService).sendSubscribeMethodCall(*_dbusClient, *_subscription, _subscribeReplyMessageHandler);
}
}
}