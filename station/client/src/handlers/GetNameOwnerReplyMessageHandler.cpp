module push.client;

using push::dbus::messages::arguments::DBusStringArgument;

namespace push::client::handlers {
GetNameOwnerReplyMessageHandler::GetNameOwnerReplyMessageHandler(
    std::shared_ptr<DBusCallGuard> dbusCallGuard,
    Logger logger
) :
    _dbusCallGuard(std::move(dbusCallGuard)),
    _logger(std::move(logger)) {
}

void GetNameOwnerReplyMessageHandler::onReturn(const DBusMethodReturnMessage &message) {
    std::shared_ptr<DBusStringArgument> address(nullptr);
    message.getArguments(_logger, address);
    _dbusCallGuard->setBrokerAddress(address->value);
}

void GetNameOwnerReplyMessageHandler::onError(const DBusErrorMessage & /*message*/) {
}

void GetNameOwnerReplyMessageHandler::onTimeout() {
}
}