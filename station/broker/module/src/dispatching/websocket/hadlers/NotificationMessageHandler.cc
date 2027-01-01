export module push.broker:dispatching.websocket.handlers.NotificationMessageHandler;
import :dispatching.websocket.handlers.Handler;
import :storage.SubscriptionsStorage;

import push.contract;
import push.dbus;
import push.messages;

namespace push {
using contract::dbus::DBusMethodCall;
using contract::dbus::client::ClientService;
using dbus::DBusIo;
using dbus::messages::DBusMethodCallMessage;
using dbus::messages::arguments::DBusMessageArgumentVariant;
using messages::NotificationMessage;

namespace broker {
using dbus::messages::arguments::DBusStringArgument;
using storage::SubscriptionsStorage;

namespace dispatching::websocket::handlers {
template <typename T>
class NotificationMessageHandler : public Handler<T> {
    std::shared_ptr<DBusIo> _dbusIo;
    std::shared_ptr<SubscriptionsStorage> _subscriptionsStorage;

  public:
    NotificationMessageHandler(
        std::shared_ptr<DBusIo> dbusIo,
        std::shared_ptr<SubscriptionsStorage> subscriptionsStorage
    ) :
        Handler<T>(),
        _dbusIo(std::move(dbusIo)),
        _subscriptionsStorage(std::move(subscriptionsStorage)) {
    }

  protected:
    [[nodiscard]]
    virtual DBusMethodCall getClientMethodCall(const ClientService &clientService) const = 0;

    void sendSubscriptionsNotification(
        const NotificationMessage::Scope &scope,
        const std::initializer_list<DBusMessageArgumentVariant> &methodArgs
    ) const {
        const std::list<Subscription> subscriptions(
            _subscriptionsStorage->findSubscriptions(scope.project, scope.application, scope.instance)
        );
        for (const Subscription &subscription : subscriptions) {
            const ClientService clientService(subscription.busName);
            const DBusMethodCall methodCall(getClientMethodCall(clientService));
            const DBusMethodCallMessage methodCallMessage(clientService, methodCall, methodArgs);
            _dbusIo->send(methodCallMessage);
        }
    }
};
}
}
}