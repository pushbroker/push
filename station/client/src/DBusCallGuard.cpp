module push.client;

namespace push::client {
DBusCallGuard::DBusCallGuard(
    std::string brokerBusName,
    Logger logger
) :
    _brokerBusName(std::move(brokerBusName)),
    _logger(std::move(logger)),
    _brokerAddress(std::nullopt) {
}

bool DBusCallGuard::isFromBroker(const DBusMessageBase &message) const {
    return !_brokerAddress.has_value() || message.getSender() == _brokerAddress.value();
}

void DBusCallGuard::setBrokerAddress(const std::string_view address) {
    _logger.debug("Broker address: {}", address);
    _brokerAddress = address;
}

void DBusCallGuard::onNameAcquired(
    const std::string_view name,
    const std::string_view address
) {
    if (name == _brokerBusName)
        setBrokerAddress(address);
}

void DBusCallGuard::onNameLost(const std::string_view name) {
    if (name == _brokerBusName) {
        _logger.debug("Broker address lost");
        _brokerAddress.reset();
    }
}
}