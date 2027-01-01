#include <gtest/gtest.h>

import push.common;

using push::concepts::is_smart_pointer_v;

TEST(
    IsSmartPointerTest,
    PositiveCases
) {
    ASSERT_TRUE(is_smart_pointer_v<std::unique_ptr<int>>);
    ASSERT_TRUE(is_smart_pointer_v<std::shared_ptr<int>>);
    ASSERT_TRUE(is_smart_pointer_v<std::weak_ptr<int>>);
}

TEST(
    IsSmartPointerTest,
    NegativeCases
) {
    ASSERT_FALSE(is_smart_pointer_v<int>);
    ASSERT_FALSE(is_smart_pointer_v<int *>);
}