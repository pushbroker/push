module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
const std::string_view DBusArrayArgument::signature = DBUS_TYPE_ARRAY_AS_STRING;

std::string_view DBusArrayArgument::getContentSignature() const {
    return contentSignature;
}
}