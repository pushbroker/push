module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
const std::string_view DBusBooleanArgument::signature = DBUS_TYPE_BOOLEAN_AS_STRING;

DBusBooleanArgument::DBusBooleanArgument(const bool value) :
    DBusMessageArgument(),
    value(value) {
}
}