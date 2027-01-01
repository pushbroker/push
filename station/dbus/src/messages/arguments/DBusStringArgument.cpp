module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
const std::string_view DBusStringArgument::signature = DBUS_TYPE_STRING_AS_STRING;

DBusStringArgument::DBusStringArgument(std::string value) :
    DBusMessageArgument(),
    value(std::move(value)) {
}
}