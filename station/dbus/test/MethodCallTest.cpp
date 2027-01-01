#include <gtest/gtest.h>

import std;
import cppism.logging;
import push.contract;
import push.dbus;
import push.dbus.test;

using cppism::logging::Logger;
using push::contract::dbus::DBusMethodCall;
using push::contract::dbus::core::CoreService;
using push::dbus::async::DBusReplyException;
using push::dbus::messages::DBusMethodCallMessage;
using push::dbus::messages::DBusMethodReturnMessage;
using push::dbus::messages::arguments::DBusBooleanArgument;
using push::dbus::messages::arguments::DBusInt32Argument;
using push::dbus::messages::arguments::DBusMessageArgumentVariant;
using push::dbus::messages::arguments::DBusStringArgument;
using push::dbus::test::TestDBusClient;
using push::dbus::test::TestLogger;
using push::dbus::test::TestTask;

namespace {
class MethodCallTest : public ::testing::Test {
  public:
    TestLogger logger;
    TestDBusClient client;
    std::chrono::milliseconds timeout;

    MethodCallTest() :
        logger(),
        client(logger),
        timeout(100) {
    }

  protected:
    void TearDown() override {
        client.close();
        while (client.dispatch(timeout)) {
        }
    }

    static DBusMethodCallMessage createMethodCallMessage(std::initializer_list<DBusMessageArgumentVariant> arguments) {
        const CoreService coreService;
        const DBusMethodCall methodCall(coreService.path, coreService.interface, "NameHasOwner");
        return DBusMethodCallMessage(coreService, methodCall, arguments);
    }

    void waitForTaskCompleted(const TestTask &task) const {
        int maxLoops(5);
        while (!task.isCompleted()) {
            ASSERT_TRUE(client.dispatch(timeout));
            ASSERT_GT(--maxLoops, 0);
        }
    }
};
}

TEST_F(
    MethodCallTest,
    SendRecievesReturnReply
) {
    bool hasOwner(false);
    const std::function<TestTask()> sendAsync([this, &hasOwner] -> TestTask {
        const DBusMethodReturnMessage methodReturnMessage(
            co_await client.sendAsync(createMethodCallMessage({
                DBusStringArgument(CoreService().busName),
            }))
        );
        std::shared_ptr<DBusBooleanArgument> hasOwnerArgument(nullptr);
        methodReturnMessage.getArguments(logger, hasOwnerArgument);
        hasOwner = hasOwnerArgument->value;
    });

    const TestTask task(sendAsync());
    waitForTaskCompleted(task);
    ASSERT_TRUE(hasOwner);
}

TEST_F(
    MethodCallTest,
    ErrorResponseThrowsException
) {
    bool isThrown(false);
    const std::function<TestTask()> sendAsync([this, &isThrown] -> TestTask {
        try {
            const DBusMethodReturnMessage methodReturnMessage(
                co_await client.sendAsync(createMethodCallMessage({
                    DBusInt32Argument(42),
                }))
            );
        } catch (const DBusReplyException &) {
            isThrown = true;
        }
    });

    const TestTask task(sendAsync());
    waitForTaskCompleted(task);
    ASSERT_TRUE(isThrown);
}