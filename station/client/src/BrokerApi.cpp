module push.client;

namespace push {
using dbus::messages::arguments::DBusStringArgument;

namespace client {
BrokerApi::BrokerApi(BrokerService brokerService) :
    _brokerService(std::move(brokerService)) {
}

void BrokerApi::sendGetStatusMethodCall(
    const DBusIo &dbusIo,
    std::shared_ptr<handlers::GetStatusReplyMessageHandler> replyMessageHandler
) const {
    const DBusMethodCallMessage methodCallMessage(_brokerService, _brokerService.getStatusMethodCall(), {});
    dbusIo.send(methodCallMessage, std::move(replyMessageHandler));
}

void BrokerApi::sendSubscribeMethodCall(
    const DBusIo &dbusIo,
    const Subscription &subscription,
    std::shared_ptr<handlers::SubscribeReplyMessageHandler> replyMessageHandler
) const {
    const DBusMethodCallMessage methodCallMessage(
        _brokerService,
        _brokerService.getSubscriptionsObject().getSubscribeMethodCall(),
        {
            DBusStringArgument(subscription.getProject()),
            DBusStringArgument(subscription.getApplication()),
        }
    );
    dbusIo.send(methodCallMessage, std::move(replyMessageHandler));
}
}
}