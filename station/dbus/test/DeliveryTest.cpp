#include <gtest/gtest.h>

import cppism.logging;
import push.contract;
import push.dbus;
import push.dbus.test;

using cppism::logging::Logger;
using push::contract::dbus::DBusService;
using push::contract::dbus::DBusSignal;
using push::dbus::DBusIo;
using push::dbus::messages::DBusSignalMessage;
using push::dbus::test::TestDBusClient;
using push::dbus::test::TestLogger;

namespace {
struct CallbackState {
    std::string sender;
};

void onSignal(
    const DBusIo & /*dbusIo*/,
    const DBusSignalMessage &signalMessage,
    const std::shared_ptr<void> &state
) {
    std::static_pointer_cast<CallbackState>(state)->sender = signalMessage.getSender();
}
}

TEST(
    DeliveryTest,
    SignalSentAndReceived
) {
    constexpr std::chrono::milliseconds timeout(100);
    const DBusService emitterService("push.dbus.tests.emitter", "/push/dbus/tests", "push.dbus.tests");
    const DBusSignal signal(emitterService.path, emitterService.interface, "testSignalName");
    const TestLogger logger;

    TestDBusClient emitter(emitterService.busName, logger);

    TestDBusClient client(logger);
    const std::shared_ptr<CallbackState> state(std::make_shared<CallbackState>());
    client.addSignalMatch(emitterService, signal);
    client.addHandlers(
        emitterService,
        {},
        {
            {signal, onSignal},
        },
        state
    );

    const DBusSignalMessage message(signal, {});
    emitter.send(message);

    int maxLoops(5);
    while (state->sender.empty()) {
        ASSERT_TRUE(emitter.dispatch(timeout));
        ASSERT_TRUE(client.dispatch(timeout));
        ASSERT_GT(--maxLoops, 0);
    }

    client.close();
    emitter.close();
    while (client.dispatch(timeout)) {
    }
    while (emitter.dispatch(timeout)) {
    }
}