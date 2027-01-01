export module push.broker:dispatching.websocket.handlers.SessionServerMessageHandler;
import :dispatching.websocket.handlers.Handler;

import push.messages;

namespace push {
using messages::session::SessionServerMessage;
using messages::session::SessionServerNotificationMessage;

namespace broker::dispatching::websocket::handlers {
class SessionServerMessageHandler : public Handler<SessionServerMessage> {
    std::unique_ptr<Handler<SessionServerNotificationMessage>> _notificationMessageHandler;

  public:
    explicit SessionServerMessageHandler(
        std::unique_ptr<Handler<SessionServerNotificationMessage>> notificationMessageHandler
    ) :
        Handler(),
        _notificationMessageHandler(std::move(notificationMessageHandler)) {
    }

    [[nodiscard]]
    Task<bool> handleAsync(
        const std::shared_ptr<SessionServerMessage> message,
        Logger logger
    ) override {
        if (const std::shared_ptr<SessionServerNotificationMessage> notificationResponse(
                std::dynamic_pointer_cast<SessionServerNotificationMessage>(message)
            );
            notificationResponse)
            co_return co_await _notificationMessageHandler->handleAsync(notificationResponse, std::move(logger));
        co_return false;
    }
};
}
}