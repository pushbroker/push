module;
#include <dbus/dbus.h>
module push.dbus;

using push::dbus::async::DBusReplyMessageAwaitable;
using push::dbus::messages::DBusReplyMessageVariant;

namespace push::dbus {
namespace {
struct ReplyMessageHandlerWrapper {
    std::shared_ptr<DBusReplyMessageHandler> handler;
};
}

DBusIo::DBusIo(DBusConnection *connection) :
    _connection(connection) {
    dbus_connection_ref(_connection);
}

DBusIo::~DBusIo() {
    dbus_connection_unref(_connection);
}

void DBusIo::send(const DBusMessageBase &message) const {
    if (dbus_connection_send(_connection, message.getPtr(), nullptr) == FALSE)
        throw DBusException("DBus message sending failed");
}

void DBusIo::send(
    const DBusMethodCallMessage &methodCallMessage,
    const std::shared_ptr<DBusReplyMessageHandler> &replyMessageHandler,
    const std::chrono::milliseconds timeout
) const {
    DBusPendingCall *pendingCall(nullptr);
    if (dbus_connection_send_with_reply(
            _connection, methodCallMessage.getPtr(), &pendingCall, Cast::Long::toInt(timeout.count())
        ) == FALSE)
        throw DBusException("DBus method call sending failed");
    auto *wrapper(new ReplyMessageHandlerWrapper(replyMessageHandler));
    if (dbus_pending_call_set_notify(pendingCall, &onPendingCallCompleted, wrapper, freePtr) != TRUE) {
        freePtr(wrapper);
        dbus_pending_call_unref(pendingCall);
        throw DBusException("DBus pending call completion notification handler setup failed");
    }
}

[[nodiscard]]
Task<DBusMethodReturnMessage> DBusIo::sendAsync(
    const DBusMethodCallMessage methodCallMessage,
    const std::chrono::milliseconds timeout
) const {
    const std::shared_ptr<DBusReplyMessageAwaitable> callbackAwaitable(std::make_shared<DBusReplyMessageAwaitable>());
    send(methodCallMessage, callbackAwaitable, timeout);
    co_return co_await *callbackAwaitable;
}

void DBusIo::onPendingCallCompleted(
    DBusPendingCall *pendingCall,
    void *data
) {
    DBusMessage *reply(dbus_pending_call_steal_reply(pendingCall));
    dbus_pending_call_unref(pendingCall);
    const std::shared_ptr<DBusReplyMessageHandler> replyMessageHandler(
        static_cast<ReplyMessageHandlerWrapper *>(data)->handler
    );

    try {
        if (reply == nullptr) {
            replyMessageHandler->onTimeout();
        } else {
            switch (const int messageType = dbus_message_get_type(reply)) {
                case DBUS_MESSAGE_TYPE_METHOD_RETURN:
                    replyMessageHandler->onReturn(DBusMethodReturnMessage(reply));
                    break;
                case DBUS_MESSAGE_TYPE_ERROR:
                    replyMessageHandler->onError(DBusErrorMessage(reply));
                    break;
                default:
                    throw DBusException(
                        "Expected reply message but [{}] {}", messageType, dbus_message_type_to_string(messageType)
                    );
            }
        }
    } catch (...) {
        dbus_message_unref(reply);
        throw;
    }
    dbus_message_unref(reply);
}

void DBusIo::freePtr(void *data) {
    delete static_cast<ReplyMessageHandlerWrapper *>(data);
}
}
