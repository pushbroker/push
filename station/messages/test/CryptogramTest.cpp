#include <gtest/gtest.h>

import push.common;
import push.messages;

using push::Buffer;
using push::messages::Cryptogram;

TEST(
    CryptogramTest,
    Equals
) {
    const Buffer digits{static_cast<std::byte>(1), static_cast<std::byte>(2), static_cast<std::byte>(3)};
    const Buffer alphas{'a', 'b', 'c'};

    ASSERT_EQ(Cryptogram(digits, alphas), Cryptogram(digits, alphas));
    ASSERT_NE(Cryptogram(digits, alphas), Cryptogram(digits, digits));
    ASSERT_NE(Cryptogram(digits, alphas), Cryptogram(alphas, alphas));
    ASSERT_NE(Cryptogram(digits, alphas), Cryptogram(alphas, digits));
}