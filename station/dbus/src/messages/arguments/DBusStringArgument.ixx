export module push.dbus:messages.arguments.DBusStringArgument;
import :messages.arguments.DBusMessageArgument;

namespace push::dbus::messages::arguments {
export struct DBusStringArgument : public DBusMessageArgument {
    static const std::string_view signature;

    std::string value;

    explicit DBusStringArgument(std::string value);
};
}