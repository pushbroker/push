export module push.dbus:messages.arguments.DBusDictionaryArgument;
import :messages.arguments.DBusDictionaryEntryArgument;

namespace push::dbus::messages::arguments {
export struct DBusDictionaryArgument : public DBusMessageArgument {
    std::string contentSignature;
    std::list<DBusDictionaryEntryArgument> value;

    template <typename TKey, typename TValue>
    DBusDictionaryArgument(const std::initializer_list<std::pair<TKey, TValue>> &items) :
        DBusMessageArgument(),
        contentSignature(buildContentSignature(getArgumentSignature<TKey>(), getArgumentSignature<TValue>())),
        value() {
        for (const std::pair<TKey, TValue> &item : items) {
            DBusDictionaryEntryArgument entryArgument(item.first, item.second);
            value.push_back(entryArgument);
        }
    }

    [[nodiscard]]
    std::string_view getContentSignature() const;

  private:
    [[nodiscard]]
    static std::string buildContentSignature(
        std::string_view keySignature,
        std::string_view valueSignature
    );
};
}