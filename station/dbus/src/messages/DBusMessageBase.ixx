module;
#include <dbus/dbus.h>
export module push.dbus:messages.DBusMessageBase;
import :DBusException;
import :messages.arguments.DBusMessageArgumentsReader;
import :messages.arguments.DBusMessageArgumentVariant;

import cppism.logging;

namespace push {
using cppism::logging::Logger;

namespace dbus {
using messages::arguments::DBusMessageArgument;
using messages::arguments::DBusMessageArgumentsReader;
using messages::arguments::DBusMessageArgumentVariant;

namespace messages {
export class DBusMessageBase {
    DBusMessage *_message;

  protected:
    explicit DBusMessageBase(DBusMessage *message);

    DBusMessageBase(
        DBusMessage *message,
        const std::initializer_list<DBusMessageArgumentVariant> &arguments
    );

  public:
    DBusMessageBase(const DBusMessageBase &other);

    DBusMessageBase(DBusMessageBase &&other) noexcept;

    DBusMessageBase &operator=(const DBusMessageBase &other);

    DBusMessageBase &operator=(DBusMessageBase &&other) noexcept;

    virtual ~DBusMessageBase();

    [[nodiscard]]
    DBusMessage *getPtr() const;

    [[nodiscard]]
    std::string getMemberName() const;

    [[nodiscard]]
    std::string getSender() const;

    [[nodiscard]]
    DBusMessageArgumentsReader getArguments() const;

    template <typename... Ts>
    void getArguments(
        const Logger &logger,
        std::shared_ptr<Ts> &...targets
    ) const {
        const DBusMessageArgumentsReader reader(getArguments());
        DBusMessageArgumentsReader::Iterator iterator(reader.begin());
        checkArgumentSets(iterator, sizeof...(Ts), logger);
        (assign(*iterator++, targets), ...);
    }

  private:
    void checkArgumentSets(
        const DBusMessageArgumentsReader::Iterator &iterator,
        std::size_t targetsCount,
        const Logger &logger
    ) const;

    template <std::derived_from<DBusMessageArgument> T>
    static void assign(
        const std::shared_ptr<DBusMessageArgument> &source,
        std::shared_ptr<T> &target
    ) {
        if (source == nullptr)
            throw std::invalid_argument("Source pointer is null");
        target = std::dynamic_pointer_cast<T>(source);
        if (target == nullptr)
            throw DBusException("Expected argument of {} but {}", typeid(T).name(), typeid(source).name());
    }
};
}
}
}