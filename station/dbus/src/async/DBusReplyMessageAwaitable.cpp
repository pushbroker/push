module push.dbus;

namespace push::dbus::async {
DBusReplyMessageAwaitable::DBusReplyMessageAwaitable() :
    _handle(nullptr),
    _result(std::unexpect) {
}

bool DBusReplyMessageAwaitable::await_ready() {
    return false;
}

void DBusReplyMessageAwaitable::await_suspend(std::coroutine_handle<> handle) {
    _handle = handle;
}

DBusMethodReturnMessage DBusReplyMessageAwaitable::await_resume() {
    if (_result.has_value())
        return _result.value();
    if (_result.error().has_value())
        throw DBusReplyException(_result.error().value());
    throw DBusReplyException("DBus method call timeout");
}

void DBusReplyMessageAwaitable::onReturn(const DBusMethodReturnMessage &message) {
    _result = message;
    _handle.resume();
}

void DBusReplyMessageAwaitable::onError(const DBusErrorMessage &message) {
    _result = std::unexpected(message);
    _handle.resume();
}

void DBusReplyMessageAwaitable::onTimeout() {
    _result = std::unexpected(std::nullopt);
    _handle.resume();
}
}