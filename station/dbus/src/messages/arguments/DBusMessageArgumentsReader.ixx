module;
#include <dbus/dbus.h>
export module push.dbus:messages.arguments.DBusMessageArgumentsReader;
import :messages.arguments.DBusMessageArgument;

namespace push::dbus::messages::arguments {
export class DBusMessageArgumentsReader {
  public:
    class Iterator {
        DBusMessageIter _current;
        bool _hasNext;
        std::size_t _size;

      public:
        Iterator(
            DBusMessageIter iterator,
            std::size_t size
        );

        explicit Iterator(DBusMessage *message);

        std::shared_ptr<DBusMessageArgument> operator*() const;

        Iterator &operator++();

        Iterator operator++(int);

        bool operator!=(const std::default_sentinel_t & /*unused*/) const;

        [[nodiscard]]
        std::size_t size() const noexcept;

      private:
        static std::shared_ptr<DBusMessageArgument> getArgument(DBusMessageIter iterator);

        template <typename R>
        static R getBasicArgument(DBusMessageIter iterator);
    };

  private:
    DBusMessage *_message;

  public:
    explicit DBusMessageArgumentsReader(DBusMessage *message);

    DBusMessageArgumentsReader(const DBusMessageArgumentsReader &other) = delete;

    DBusMessageArgumentsReader(DBusMessageArgumentsReader &&other) noexcept = delete;

    DBusMessageArgumentsReader &operator=(const DBusMessageArgumentsReader &other) = delete;

    DBusMessageArgumentsReader &operator=(DBusMessageArgumentsReader &&other) noexcept = delete;

    virtual ~DBusMessageArgumentsReader();

    [[nodiscard]]
    Iterator begin() const;

    [[nodiscard]]
    std::default_sentinel_t end() const;
};
}