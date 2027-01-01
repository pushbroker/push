module;
#include <dbus/dbus.h>
module push.dbus;

using push::dbus::messages::DBusReplyMessageVariant;

namespace push::dbus::routing {
DBusHandlerResult DBusRouteHandlers::onObjectPath(
    DBusConnection *connection,
    DBusMessage *message,
    void *data
) {
    const DBusIo dbusIo(connection);
    const DBusRouteObject *routeObject(static_cast<DBusRouteObject *>(data));

    DBusHandlerResult handlerResult(DBusHandlerResult::DBUS_HANDLER_RESULT_NOT_YET_HANDLED);
    switch (const int messageType = dbus_message_get_type(message)) {
        case DBUS_MESSAGE_TYPE_METHOD_CALL:
            if (processMethodCall(DBusMethodCallMessage(message), routeObject, dbusIo))
                handlerResult = DBUS_HANDLER_RESULT_HANDLED;
            break;
        case DBUS_MESSAGE_TYPE_SIGNAL:
            if (processSignal(DBusSignalMessage(message), routeObject, dbusIo))
                handlerResult = DBUS_HANDLER_RESULT_HANDLED;
            break;
        default:
            throw DBusException(
                "DBus message [{}] {}  is not supported", messageType, dbus_message_type_to_string(messageType)
            );
    }
    return handlerResult;
}

bool DBusRouteHandlers::processMethodCall(
    const DBusMethodCallMessage &methodCallMessage,
    const DBusRouteObject *routeObject,
    const DBusIo &dbusIo
) {
    const std::optional<DBusMethodCallMessageHandler> member(
        routeObject->findMethodCallHandler(methodCallMessage.getMemberName())
    );
    if (member.has_value()) {
        const DBusMethodCallMessageHandler &handler(member.value());
        const DBusReplyMessageVariant replyMessage(handler(methodCallMessage, routeObject->getState()));
        if (methodCallMessage.isReplyExpected()) {
            std::visit(
                [&dbusIo](const auto &variant) -> void {
                    dbusIo.send(variant);
                },
                replyMessage
            );
        }
    }
    return member.has_value();
}

bool DBusRouteHandlers::processSignal(
    const DBusSignalMessage &signalMessage,
    const DBusRouteObject *routeObject,
    const DBusIo &dbusIo
) {
    const std::optional<DBusSignalMessageHandler> member(routeObject->findSignalHandler(signalMessage.getMemberName()));
    if (member.has_value()) {
        const DBusSignalMessageHandler &handler(member.value());
        handler(dbusIo, signalMessage, routeObject->getState());
    }
    return member.has_value();
}

DBusHandlerResult DBusRouteHandlers::onFallback(
    DBusConnection * /*unused*/,
    DBusMessage *message,
    void *data
) {
    static_cast<Logger *>(data)->warn(
        "DBus handler not found: interface {}, path {}, {}, {}",
        dbus_message_get_interface(message),
        dbus_message_get_path(message),
        dbus_message_type_to_string(dbus_message_get_type(message)),
        dbus_message_get_member(message)
    );
    return DBUS_HANDLER_RESULT_NOT_YET_HANDLED;
}
}