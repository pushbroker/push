export module push.broker:dispatching.websocket.handlers.SessionServerNotificationMessageHandler;
import :dispatching.websocket.handlers.Handler;
import :storage.Storage;

namespace push {
using messages::DataNotificationMessage;
using messages::NotificationMessage;
using messages::ToastNotificationMessage;
using messages::session::SessionServerNotificationMessage;

namespace broker {
using storage::Storage;
using upstream::GatewayClient;

namespace dispatching::websocket::handlers {
class SessionServerNotificationMessageHandler : public Handler<SessionServerNotificationMessage> {
    std::unique_ptr<Handler<DataNotificationMessage>> _dataNotificationMessageHandler;
    std::unique_ptr<Handler<ToastNotificationMessage>> _toastNotificationMessageHandler;
    std::shared_ptr<Storage> _storage;
    std::shared_ptr<AppConfig> _appConfig;

  public:
    SessionServerNotificationMessageHandler(
        std::unique_ptr<Handler<DataNotificationMessage>> dataNotificationMessageHandler,
        std::unique_ptr<Handler<ToastNotificationMessage>> toastNotificationMessageHandler,
        std::shared_ptr<Storage> storage,
        std::shared_ptr<AppConfig> appConfig
    ) :
        Handler(),
        _dataNotificationMessageHandler(std::move(dataNotificationMessageHandler)),
        _toastNotificationMessageHandler(std::move(toastNotificationMessageHandler)),
        _storage(std::move(storage)),
        _appConfig(std::move(appConfig)) {
    }

    [[nodiscard]]
    Task<bool> handleAsync(
        const std::shared_ptr<SessionServerNotificationMessage> message,
        Logger logger
    ) override {
        const NotificationMessage::Scope scope(message->notification->scope);
        logger.info(
            "Notification id: {}, project: {}, application: {}, instance: {}",
            message->notification->id,
            scope.project,
            scope.application,
            scope.instance.value_or("(null)")
        );
        bool isHandled(false);
        if (const std::shared_ptr<DataNotificationMessage> dataNotification(
                std::dynamic_pointer_cast<DataNotificationMessage>(message->notification)
            );
            dataNotification) {
            isHandled = co_await _dataNotificationMessageHandler->handleAsync(dataNotification, logger);
        } else if (
            const std::shared_ptr<ToastNotificationMessage> toastNotification(
                std::dynamic_pointer_cast<ToastNotificationMessage>(message->notification)
            );
            toastNotification
        ) {
            isHandled = co_await _toastNotificationMessageHandler->handleAsync(toastNotification, logger);
        }
        GatewayClient(_appConfig->getServerUrl(), logger)
            .createDelivery(_storage->getApiToken(), message->notification->id, isHandled);
        co_return isHandled;
    }
};
}
}
}