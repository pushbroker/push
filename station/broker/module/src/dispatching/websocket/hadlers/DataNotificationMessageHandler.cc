export module push.broker:dispatching.websocket.handlers.DataNotificationMessageHandler;
import :dispatching.websocket.handlers.NotificationMessageHandler;

namespace push {
using messages::DataNotificationMessage;

namespace broker::dispatching::websocket::handlers {
class DataNotificationMessageHandler : public NotificationMessageHandler<DataNotificationMessage> {
  public:
    DataNotificationMessageHandler(
        std::shared_ptr<DBusIo> dbusIo,
        std::shared_ptr<SubscriptionsStorage> subscriptionsStorage
    ) :
        NotificationMessageHandler(std::move(dbusIo), std::move(subscriptionsStorage)) {
    }

    [[nodiscard]]
    Task<bool> handleAsync(
        const std::shared_ptr<DataNotificationMessage> message,
        Logger /*logger*/
    ) override {
        sendSubscriptionsNotification(
            message->scope,
            {
                DBusStringArgument(std::format("{}", message->id)),
                DBusStringArgument(message->content),
            }
        );
        co_return true;
    }

  protected:
    [[nodiscard]]
    DBusMethodCall getClientMethodCall(const ClientService &clientService) const override {
        return clientService.getNotificationsObject().getDataMethodCall();
    }
};
}
}