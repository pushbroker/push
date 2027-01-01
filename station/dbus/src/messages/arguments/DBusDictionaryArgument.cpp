module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
std::string_view DBusDictionaryArgument::getContentSignature() const {
    return contentSignature;
}

std::string DBusDictionaryArgument::buildContentSignature(
    const std::string_view keySignature,
    const std::string_view valueSignature
) {
    return std::format(
        "{}{}{}{}",
        DBUS_DICT_ENTRY_BEGIN_CHAR_AS_STRING,
        keySignature,
        valueSignature,
        DBUS_DICT_ENTRY_END_CHAR_AS_STRING
    );
}
}