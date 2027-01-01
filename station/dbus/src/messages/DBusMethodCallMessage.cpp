module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages {
DBusMethodCallMessage::DBusMethodCallMessage(DBusMessage *message) :
    DBusMessageBase(message) {
}

DBusMethodCallMessage::DBusMethodCallMessage(
    const DBusService &service,
    const DBusMethodCall &methodCall,
    const std::initializer_list<DBusMessageArgumentVariant> &arguments
) :
    DBusMessageBase(
        dbus_message_new_method_call(
            service.busName.c_str(), methodCall.path.c_str(), methodCall.interface.c_str(), methodCall.name.c_str()
        ),
        arguments
    ) {
}

bool DBusMethodCallMessage::isReplyExpected() const {
    return dbus_message_get_no_reply(getPtr()) == 0;
}
}