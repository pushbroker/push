#include <gtest/gtest.h>

import push.common;

using push::exceptions::Exception;

TEST(
    ExceptionTest,
    ContainsMessage
) {
    const std::string message("Test Message");
    const Exception exception(message);
    ASSERT_STREQ(exception.what(), message.c_str());
}

TEST(
    ExceptionTest,
    ContainsFormatMessage
) {
    const Exception exception("message {} with {} placeholders", 1, "abc");
    ASSERT_STREQ(exception.what(), "message 1 with abc placeholders");
}

TEST(
    ExceptionTest,
    InheritedFromStdException
) {
    bool isCaught(false);
    try {
        throw Exception("Message");
    } catch (const std::exception &) {
        isCaught = true;
    }
    ASSERT_TRUE(isCaught);
}