export module push.dbus.test:TestDBusClient;

import std;
import cppism.logging;
import push.contract;
import push.dbus;

namespace push {
using cppism::logging::Logger;

using contract::dbus::core::CoreService;
using contract::dbus::core::LocalObject;
using dbus::messages::DBusSignalMessage;
using dbus::messages::arguments::DBusStringArgument;

namespace dbus::test {
export class TestDBusClient : public DBusClient {
    struct State {
        Logger logger;

        explicit State(Logger logger) :
            logger(std::move(logger)) {
        }
    };

    std::shared_ptr<State> _state;

  public:
    explicit TestDBusClient(Logger logger) :
        DBusClient(logger),
        _state(std::make_shared<State>(std::move(logger))) {
        initHandlers();
    }

    TestDBusClient(
        const std::string &busName,
        Logger logger
    ) :
        DBusClient(busName, logger),
        _state(std::make_shared<State>(std::move(logger))) {
        initHandlers();
    }

  private:
    void initHandlers() const {
        const CoreService coreService;
        addHandlers(
            coreService,
            {},
            {
                {coreService.getNameAcquiredSignal(), onNameAcquired},
            },
            _state
        );
        const LocalObject coreLocalObject(coreService.getLocalObject());
        addHandlers(
            coreLocalObject,
            {},
            {
                {coreLocalObject.getDisconnectedSignal(), onDisconnected},
            },
            _state
        );
    }

    static void onNameAcquired(
        const DBusIo & /*dbusIo*/,
        const DBusSignalMessage &message,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<State> handlerState(std::static_pointer_cast<State>(state));
        std::shared_ptr<DBusStringArgument> nameArgument(nullptr);
        message.getArguments(handlerState->logger, nameArgument);
        handlerState->logger.info("DBus name {} acquired", nameArgument->value);
    }

    static void onDisconnected(
        const DBusIo & /*dbusIo*/,
        const DBusSignalMessage & /*message*/,
        const std::shared_ptr<void> &state
    ) {
        const std::shared_ptr<State> handlerState(std::static_pointer_cast<State>(state));
        handlerState->logger.info("DBus connection closed");
    }
};
}
}