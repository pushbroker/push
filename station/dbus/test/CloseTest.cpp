#include <gtest/gtest.h>

import push.dbus;
import push.dbus.test;

using push::dbus::test::TestDBusClient;
using push::dbus::test::TestLogger;

TEST(
    CloseTest,
    ConnectionCloses
) {
    constexpr std::chrono::milliseconds timeout(100);
    const TestLogger logger;
    TestDBusClient dbusClient(logger);

    bool isOpen(dbusClient.dispatch(timeout));
    ASSERT_TRUE(isOpen);

    dbusClient.close();
    for (int i = 0; isOpen && i < 5; ++i) {
        isOpen = dbusClient.dispatch(timeout);
    }
    ASSERT_FALSE(isOpen);
}