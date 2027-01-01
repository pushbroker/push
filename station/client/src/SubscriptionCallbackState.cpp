module push.client;

namespace push::client {
SubscriptionCallbackState::SubscriptionCallbackState(
    std::shared_ptr<Subscription> subscription,
    BrokerService brokerService,
    std::shared_ptr<DBusCallGuard> dbusCallGuard,
    std::shared_ptr<handlers::SubscribeReplyMessageHandler> subscribeReplyMessageHandler,
    std::shared_ptr<handlers::GetStatusReplyMessageHandler> getStatusReplyMessageHandler,
    Logger logger
) :
    subscription(std::move(subscription)),
    brokerService(std::move(brokerService)),
    dbusCallGuard(std::move(dbusCallGuard)),
    subscribeReplyMessageHandler(std::move(subscribeReplyMessageHandler)),
    getStatusReplyMessageHandler(std::move(getStatusReplyMessageHandler)),
    logger(std::move(logger)) {
}
}