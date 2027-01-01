export module push.dbus:messages.arguments.DBusVariantArgument;
import :messages.arguments.DBusMessageArgumentVariant;

namespace push::dbus::messages::arguments {
export struct DBusVariantArgument : public DBusMessageArgument {
    static const std::string_view signature;

    DBusMessageArgumentVariant value;

    explicit DBusVariantArgument(DBusMessageArgumentVariant value);

    [[nodiscard]]
    std::string_view getContentSignature() const;
};
}