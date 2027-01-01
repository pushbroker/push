module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
const std::string_view DBusInt32Argument::signature = DBUS_TYPE_BOOLEAN_AS_STRING;

DBusInt32Argument::DBusInt32Argument(const std::int32_t value) :
    DBusMessageArgument(),
    value(value) {
}
}