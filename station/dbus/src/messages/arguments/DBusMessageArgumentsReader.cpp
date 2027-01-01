module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus::messages::arguments {
DBusMessageArgumentsReader::DBusMessageArgumentsReader(DBusMessage *message) :
    _message(message) {
    dbus_message_ref(_message);
}

DBusMessageArgumentsReader::~DBusMessageArgumentsReader() {
    dbus_message_unref(_message);
}

DBusMessageArgumentsReader::Iterator DBusMessageArgumentsReader::begin() const {
    return Iterator(_message);
}

std::default_sentinel_t DBusMessageArgumentsReader::end() const {
    return std::default_sentinel;
}

DBusMessageArgumentsReader::Iterator::Iterator(
    DBusMessageIter iterator,
    std::size_t size
) :
    _current(std::move(iterator)),
    _hasNext(dbus_message_iter_has_next(&_current) == TRUE),
    _size(size) {
}

DBusMessageArgumentsReader::Iterator::Iterator(DBusMessage *message) :
    _current(),
    _hasNext(dbus_message_iter_init(message, &_current) == TRUE),
    _size(0) {
    if (_hasNext) {
        DBusMessageIter iterator(_current);
        do {
            ++_size;
        } while (dbus_message_iter_next(&iterator) == TRUE);
    }
}

std::shared_ptr<DBusMessageArgument> DBusMessageArgumentsReader::Iterator::operator*() const {
    return getArgument(_current);
}

DBusMessageArgumentsReader::Iterator &DBusMessageArgumentsReader::Iterator::operator++() {
    _hasNext = dbus_message_iter_next(&_current) == TRUE;
    return *this;
}

DBusMessageArgumentsReader::Iterator DBusMessageArgumentsReader::Iterator::operator++(int) {
    Iterator temp(_current, _size);
    ++(*this);
    return temp;
}

bool DBusMessageArgumentsReader::Iterator::operator!=(const std::default_sentinel_t & /*unused*/) const {
    return _hasNext;
}

std::size_t DBusMessageArgumentsReader::Iterator::size() const noexcept {
    return _size;
}

std::shared_ptr<DBusMessageArgument> DBusMessageArgumentsReader::Iterator::getArgument(DBusMessageIter iterator) {
    switch (dbus_message_iter_get_arg_type(&iterator)) {
        case DBUS_TYPE_BOOLEAN:
            return std::make_shared<DBusBooleanArgument>(getBasicArgument<dbus_bool_t>(iterator) == TRUE);
        case DBUS_TYPE_UINT32:
            return std::make_shared<DBusUInt32Argument>(getBasicArgument<std::uint32_t>(iterator));
        case DBUS_TYPE_STRING:
            return std::make_shared<DBusStringArgument>(std::string(getBasicArgument<char *>(iterator)));
    }
    const std::unique_ptr<char, decltype(&dbus_free)> signature(dbus_message_iter_get_signature(&iterator), &dbus_free);
    throw DBusException("DBus argument type '{}' reading is not implemented", signature.get());
}

template <typename R>
R DBusMessageArgumentsReader::Iterator::getBasicArgument(DBusMessageIter iterator) {
    R value;
    dbus_message_iter_get_basic(&iterator, &value);
    return value;
}
}