export module push.dbus:messages.arguments.DBusInt32Argument;
import :messages.arguments.DBusMessageArgument;

namespace push::dbus::messages::arguments {
export struct DBusInt32Argument : public DBusMessageArgument {
    static const std::string_view signature;

    std::int32_t value;

    explicit DBusInt32Argument(std::int32_t value);
};
}