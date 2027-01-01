#include <gtest/gtest.h>

import push.common;

using push::Uuid;
using push::exceptions::Exception;

TEST(
    UuidTest,
    Equals
) {
    constexpr std::uint64_t msb(1);
    constexpr std::uint64_t lsb(2);
    const Uuid first(msb, lsb);
    const Uuid second(msb, lsb);
    ASSERT_EQ(first, second);
}

TEST(
    UuidTest,
    GeneratesRandomUuid
) {
    const Uuid first(Uuid::generateV7());
    const Uuid second(Uuid::generateV7());
    ASSERT_NE(first, second);
}

TEST(
    UuidTest,
    CorrectNil
) {
    const Uuid nil(Uuid::nil());
    ASSERT_EQ(nil.mostSignificantBits, 0UL);
    ASSERT_EQ(nil.leastSignificantBits, 0UL);
}

TEST(
    UuidTest,
    Format
) {
    const Uuid value(0xFDB9753102468ACE, 0xECA8642013579BDF);
    ASSERT_EQ("fdb97531-0246-8ace-eca8-642013579bdf", std::format("{}", value));
}

TEST(
    UuidTest,
    Parse
) {
    const Uuid value(Uuid::parse("12345678-90AB-cdef-1357-9bdf24680ace"));
    ASSERT_EQ(value.mostSignificantBits, 0x1234567890ABCDEF);
    ASSERT_EQ(value.leastSignificantBits, 0x13579BDF24680ACE);
}

TEST(
    UuidTest,
    ParseThrwsIfInvalidInput
) {
    ASSERT_THROW(Uuid::parse("12345678-9ABC-def0-1234-567890abcde"), Exception);
    ASSERT_THROW(Uuid::parse("12345678-9ABC-def0-1234-567890abcdef1"), Exception);
    ASSERT_THROW(Uuid::parse("12345678-9ABC-def0-1234-567890abcdeg"), Exception);
}