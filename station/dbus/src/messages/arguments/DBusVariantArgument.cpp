module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
const std::string_view DBusVariantArgument::signature = DBUS_TYPE_VARIANT_AS_STRING;

DBusVariantArgument::DBusVariantArgument(DBusMessageArgumentVariant value) :
    DBusMessageArgument(),
    value(std::move(value)) {
}

std::string_view DBusVariantArgument::getContentSignature() const {
    return std::string_view();
}
}