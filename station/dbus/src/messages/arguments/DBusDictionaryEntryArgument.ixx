export module push.dbus:messages.arguments.DBusDictionaryEntryArgument;
import :messages.arguments.DBusMessageArgumentVariant;

namespace push::dbus::messages::arguments {
export struct DBusDictionaryEntryArgument : public DBusMessageArgument {
    DBusMessageArgumentVariant key;
    DBusMessageArgumentVariant value;

    template <typename TKey, typename TValue>
    DBusDictionaryEntryArgument(
        TKey key,
        TValue value
    ) :
        DBusMessageArgument(),
        key(key),
        value(value) {
    }
};
}