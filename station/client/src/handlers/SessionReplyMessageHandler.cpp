module push.client;

using push::dbus::async::DBusReplyException;

namespace push::client::handlers {
SessionReplyMessageHandler::SessionReplyMessageHandler(
    std::shared_ptr<Subscription> subscription,
    std::shared_ptr<DBusClient> dbusClient
) :
    _subscription(std::move(subscription)),
    _dbusClient(std::move(dbusClient)) {
}

void SessionReplyMessageHandler::onError(const DBusErrorMessage &message) {
    _subscription->onConnectionError(DBusReplyException::getErrorMessage(message));
    _dbusClient->close();
}

void SessionReplyMessageHandler::onTimeout() {
    _subscription->onConnectionTimeout();
    _dbusClient->close();
}
}