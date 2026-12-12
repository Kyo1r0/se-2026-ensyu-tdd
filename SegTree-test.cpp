#include <gtest/gtest.h>
#include "SegTree.cpp"

// a[p] を x に更新すると、区間 [p, p+1) の取得結果が x になる
TEST(SegTreeTest, ProdOfSingleElementReturnsSetValue) {
    SegTree seg(4);
    seg.set(2, 5);
    EXPECT_EQ(seg.prod(2, 3), 5);
}