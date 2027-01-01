export module push.dbus:messages.arguments.DBusArrayArgument;
import :messages.arguments.DBusMessageArgumentVariant;

namespace push::dbus::messages::arguments {
export struct DBusArrayArgument : public DBusMessageArgument {
    static const std::string_view signature;

    std::string_view contentSignature;
    std::list<DBusMessageArgumentVariant> value;

    template <typename T>
    DBusArrayArgument(const std::initializer_list<T> &items) :
        DBusMessageArgument(),
        contentSignature(getArgumentSignature<T>()),
        value() {
        for (const T &item : items)
            value.emplace_back(item);
    }

    [[nodiscard]]
    std::string_view getContentSignature() const;
};
}