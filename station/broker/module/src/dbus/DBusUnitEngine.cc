export module push.broker:dbus.DBusUnitEngine;

import std;
import cppism.stc;
import push.dbus;

namespace push {
using cppism::stc::units::UnitEngine;

using dbus::DBusClient;

namespace broker::dbus {
export class DBusUnitEngine : public UnitEngine {
    static constexpr std::chrono::milliseconds timeout = std::chrono::milliseconds(0);

    std::shared_ptr<DBusClient> _dbusClient;

  public:
    explicit DBusUnitEngine(std::shared_ptr<DBusClient> dbusClient) :
        _dbusClient(std::move(dbusClient)) {
    }

    [[nodiscard]]
    bool tick() override {
        return _dbusClient->dispatch(timeout);
    }

    void close() override {
        UnitEngine::close();
        if (_dbusClient->isConnected())
            _dbusClient->close();
    }
};
}
}