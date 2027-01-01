module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
DBusMessageArgumentsWriter::DBusMessageArgumentsWriter(DBusMessage *message) :
    _iterator(initIterator(message)) {
}

void DBusMessageArgumentsWriter::write(const std::initializer_list<DBusMessageArgumentVariant> &arguments) {
    for (const DBusMessageArgumentVariant &argument : arguments) {
        if (!writeVariant(_iterator, argument))
            throw DBusException("DBus message arguments appending failed");
    }
}

std::unique_ptr<DBusMessageIter> DBusMessageArgumentsWriter::initIterator(DBusMessage *message) {
    std::unique_ptr<DBusMessageIter> iterator(std::make_unique<DBusMessageIter>());
    dbus_message_iter_init_append(message, iterator.get());
    return iterator;
}

dbus_bool_t DBusMessageArgumentsWriter::writeVariant(
    std::unique_ptr<DBusMessageIter> &iterator,
    const DBusMessageArgumentVariant &argument
) {
    return std::visit(
        [&iterator](const auto &typedArgument) -> dbus_bool_t {
            return write(iterator, typedArgument);
        },
        argument
    );
}

dbus_bool_t DBusMessageArgumentsWriter::write(
    std::unique_ptr<DBusMessageIter> &iterator,
    const DBusBooleanArgument &argument
) {
    return writeBasic(iterator, DBUS_TYPE_BOOLEAN, argument.value);
}

dbus_bool_t DBusMessageArgumentsWriter::write(
    std::unique_ptr<DBusMessageIter> &iterator,
    const DBusInt32Argument &argument
) {
    return writeBasic(iterator, DBUS_TYPE_INT32, argument.value);
}

dbus_bool_t DBusMessageArgumentsWriter::write(
    std::unique_ptr<DBusMessageIter> &iterator,
    const DBusUInt32Argument &argument
) {
    return writeBasic(iterator, DBUS_TYPE_UINT32, argument.value);
}

dbus_bool_t DBusMessageArgumentsWriter::write(
    std::unique_ptr<DBusMessageIter> &iterator,
    const DBusStringArgument &argument
) {
    return writeBasic(iterator, DBUS_TYPE_STRING, argument.value.data());
}

template <typename T>
dbus_bool_t DBusMessageArgumentsWriter::writeBasic(
    std::unique_ptr<DBusMessageIter> &iterator,
    const int dbusType,
    const T value
) {
    return dbus_message_iter_append_basic(iterator.get(), dbusType, static_cast<const void *>(&value));
}

dbus_bool_t DBusMessageArgumentsWriter::write(
    std::unique_ptr<DBusMessageIter> &iterator,
    const std::shared_ptr<DBusArrayArgument> &argument
) {
    return writeContainer<DBusArrayArgument, std::list<DBusMessageArgumentVariant>>(
        iterator,
        DBUS_TYPE_ARRAY,
        argument,
        [](std::unique_ptr<DBusMessageIter> &containerIterator,
           const std::list<DBusMessageArgumentVariant> &value) -> dbus_bool_t {
            for (const DBusMessageArgumentVariant &item : value) {
                if (writeVariant(containerIterator, item) == FALSE)
                    return FALSE;
            }
            return TRUE;
        }
    );
}

dbus_bool_t DBusMessageArgumentsWriter::write(
    std::unique_ptr<DBusMessageIter> &iterator,
    const std::shared_ptr<DBusDictionaryArgument> &argument
) {
    return writeContainer<DBusDictionaryArgument, std::list<DBusDictionaryEntryArgument>>(
        iterator,
        DBUS_TYPE_ARRAY,
        argument,
        [](std::unique_ptr<DBusMessageIter> &containerIterator,
           const std::list<DBusDictionaryEntryArgument> &entry) -> dbus_bool_t {
            for (const DBusDictionaryEntryArgument &item : entry) {
                std::unique_ptr<DBusMessageIter> entryIterator(std::make_unique<DBusMessageIter>());
                if (dbus_message_iter_open_container(
                        containerIterator.get(), DBUS_TYPE_DICT_ENTRY, nullptr, entryIterator.get()
                    ) == FALSE)
                    return FALSE;
                if (writeVariant(entryIterator, item.key) == FALSE ||
                    writeVariant(entryIterator, item.value) == FALSE) {
                    dbus_message_iter_abandon_container(entryIterator.get(), containerIterator.get());
                    return FALSE;
                }
            }
            return TRUE;
        }
    );
}

dbus_bool_t DBusMessageArgumentsWriter::write(
    std::unique_ptr<DBusMessageIter> &iterator,
    const std::shared_ptr<DBusVariantArgument> &argument
) {
    return writeContainer<DBusVariantArgument, DBusMessageArgumentVariant>(
        iterator,
        DBUS_TYPE_VARIANT,
        argument,
        [](std::unique_ptr<DBusMessageIter> &containerIterator,
           const DBusMessageArgumentVariant &value) -> dbus_bool_t {
            return writeVariant(containerIterator, value);
        }
    );
}

template <typename T, typename TValue>
dbus_bool_t DBusMessageArgumentsWriter::writeContainer(
    std::unique_ptr<DBusMessageIter> &iterator,
    const int dbusType,
    const std::shared_ptr<T> &argument,
    const std::function<dbus_bool_t(std::unique_ptr<DBusMessageIter> &, const TValue &)> &writeContent
) {
    std::unique_ptr<DBusMessageIter> containerIterator(std::make_unique<DBusMessageIter>());
    if (dbus_message_iter_open_container(
            iterator.get(), dbusType, argument->getContentSignature().data(), containerIterator.get()
        ) == FALSE)
        return FALSE;
    if (writeContent(containerIterator, argument->value) == FALSE) {
        dbus_message_iter_abandon_container(iterator.get(), containerIterator.get());
        return FALSE;
    }
    dbus_message_iter_close_container(iterator.get(), containerIterator.get());
    return TRUE;
}
}