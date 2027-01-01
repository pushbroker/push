module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
const std::string_view DBusUInt32Argument::signature = DBUS_TYPE_UINT32_AS_STRING;

DBusUInt32Argument::DBusUInt32Argument(const std::uint32_t value) :
    DBusMessageArgument(),
    value(value) {
}
}