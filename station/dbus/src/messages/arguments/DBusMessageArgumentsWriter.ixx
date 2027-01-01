module;
#include <dbus/dbus.h>
export module push.dbus:messages.arguments.DBusMessageArgumentsWriter;
import :messages.arguments.DBusMessageArgumentVariant;

namespace push::dbus::messages::arguments {
export class DBusMessageArgumentsWriter {
    std::unique_ptr<DBusMessageIter> _iterator;

  public:
    explicit DBusMessageArgumentsWriter(DBusMessage *message);

    void write(const std::initializer_list<DBusMessageArgumentVariant> &arguments);

  private:
    static std::unique_ptr<DBusMessageIter> initIterator(DBusMessage *message);

    static dbus_bool_t writeVariant(
        std::unique_ptr<DBusMessageIter> &iterator,
        const DBusMessageArgumentVariant &argument
    );

    static dbus_bool_t write(
        std::unique_ptr<DBusMessageIter> &iterator,
        const DBusBooleanArgument &argument
    );

    static dbus_bool_t write(
        std::unique_ptr<DBusMessageIter> &iterator,
        const DBusInt32Argument &argument
    );

    static dbus_bool_t write(
        std::unique_ptr<DBusMessageIter> &iterator,
        const DBusUInt32Argument &argument
    );

    static dbus_bool_t write(
        std::unique_ptr<DBusMessageIter> &iterator,
        const DBusStringArgument &argument
    );

    template <typename T>
    static dbus_bool_t writeBasic(
        std::unique_ptr<DBusMessageIter> &iterator,
        int dbusType,
        T value
    );

    static dbus_bool_t write(
        std::unique_ptr<DBusMessageIter> &iterator,
        const std::shared_ptr<DBusArrayArgument> &argument
    );

    static dbus_bool_t write(
        std::unique_ptr<DBusMessageIter> &iterator,
        const std::shared_ptr<DBusDictionaryArgument> &argument
    );

    static dbus_bool_t write(
        std::unique_ptr<DBusMessageIter> &iterator,
        const std::shared_ptr<DBusVariantArgument> &argument
    );

    template <typename T, typename TValue>
    static dbus_bool_t writeContainer(
        std::unique_ptr<DBusMessageIter> &iterator,
        int dbusType,
        const std::shared_ptr<T> &argument,
        const std::function<dbus_bool_t(std::unique_ptr<DBusMessageIter> &, const TValue &)> &writeContent
    );
};
}