module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages {
DBusSignalMessage::DBusSignalMessage(DBusMessage *message) :
    DBusMessageBase(message) {
}

DBusSignalMessage::DBusSignalMessage(
    const DBusSignal &signal,
    const std::initializer_list<DBusMessageArgumentVariant> &arguments
) :
    DBusMessageBase(
        dbus_message_new_signal(signal.path.c_str(), signal.interface.c_str(), signal.name.c_str()), arguments
    ) {
}
}