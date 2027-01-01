module;
#include <gtest/gtest.h>
export module push.dbus.test:TestLogger;

import cppism.logging;

namespace push {
using cppism::logging::Logger;
using cppism::logging::formats::Text;
using cppism::logging::sinks::Terminal;

namespace dbus::test {
export class TestLogger : public Logger {
  public:
    TestLogger() :
        Logger(std::make_shared<Terminal>(std::make_shared<Text>())) {
        if (const testing::TestInfo *const testInfo(testing::UnitTest::GetInstance()->current_test_info());
            testInfo != nullptr) {
            mdc().put({
                {"test-suite", testInfo->test_suite_name()},
                {"test-name", testInfo->name()},
            });
        }
    }
};
}
}