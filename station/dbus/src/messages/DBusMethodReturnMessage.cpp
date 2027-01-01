module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages {
DBusMethodReturnMessage::DBusMethodReturnMessage(DBusMessage *message) :
    DBusMessageBase(message) {
}

DBusMethodReturnMessage::DBusMethodReturnMessage(
    const DBusMethodCallMessage &message,
    const std::initializer_list<DBusMessageArgumentVariant> &arguments
) :
    DBusMessageBase(dbus_message_new_method_return(message.getPtr()), arguments) {
}
}