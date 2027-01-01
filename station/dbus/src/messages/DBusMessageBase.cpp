module;
#include <dbus/dbus.h>
module push.dbus;

namespace push::dbus {
using messages::arguments::DBusMessageArgumentsWriter;

namespace messages {
DBusMessageBase::DBusMessageBase(DBusMessage *message) :
    _message(message) {
    dbus_message_ref(message);
}

DBusMessageBase::DBusMessageBase(
    DBusMessage *message,
    const std::initializer_list<DBusMessageArgumentVariant> &arguments
) :
    _message(message) {
    if (arguments.size() != 0)
        DBusMessageArgumentsWriter(_message).write(arguments);
}

DBusMessageBase::DBusMessageBase(const DBusMessageBase &other) :
    _message(other._message) {
    dbus_message_ref(_message);
}

DBusMessageBase::DBusMessageBase(DBusMessageBase &&other) noexcept :
    _message(other._message) {
    other._message = nullptr;
}

DBusMessageBase &DBusMessageBase::operator=(const DBusMessageBase &other) {
    if (this != &other) {
        if (_message != nullptr)
            dbus_message_unref(_message);
        _message = other._message;
        dbus_message_ref(_message);
    }
    return *this;
}

DBusMessageBase &DBusMessageBase::operator=(DBusMessageBase &&other) noexcept {
    if (this != &other) {
        if (_message != nullptr)
            dbus_message_unref(_message);
        _message = other._message;
        other._message = nullptr;
    }
    return *this;
}

DBusMessageBase::~DBusMessageBase() {
    if (_message != nullptr)
        dbus_message_unref(_message);
}

DBusMessage *DBusMessageBase::getPtr() const {
    return _message;
}

std::string DBusMessageBase::getMemberName() const {
    return dbus_message_get_member(_message);
}

std::string DBusMessageBase::getSender() const {
    return dbus_message_get_sender(_message);
}

DBusMessageArgumentsReader DBusMessageBase::getArguments() const {
    return DBusMessageArgumentsReader(_message);
}

void DBusMessageBase::checkArgumentSets(
    const DBusMessageArgumentsReader::Iterator &iterator,
    const std::size_t targetsCount,
    const Logger &logger
) const {
    constexpr std::string_view messageFormat(
        "Arguments set size of {} ({}) does not match the number of expected targets ({})"
    );
    if (const std::size_t argumentsCount(std::size(iterator)); argumentsCount > targetsCount) {
        logger.warn(messageFormat, getMemberName(), argumentsCount, targetsCount);
    } else if (argumentsCount < targetsCount) {
        throw std::invalid_argument(std::format(messageFormat, getMemberName(), argumentsCount, targetsCount));
    }
}
}
}