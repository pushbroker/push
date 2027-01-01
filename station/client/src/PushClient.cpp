module push.client;

namespace push::client {
PushClient::PushClient(
    BrokerService brokerService,
    std::shared_ptr<Subscription> subscription,
    const Logger &logger
) :
    _dbusClient(std::make_shared<DBusClient>(logger)) {
    DBusHandlers::init(std::move(brokerService), _dbusClient, std::move(subscription), logger);
}

bool PushClient::dispatch(const std::chrono::milliseconds &timeout) const {
    return _dbusClient->dispatch(timeout);
}

void PushClient::close() const {
    _dbusClient->close();
}
}