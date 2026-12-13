#include <gtest/gtest.h>
#include <algorithm> 
#include "SegTree.cpp"

int op_sum(int a,int b){ return a + b; }

// a[p] を x に更新すると、区間 [p, p+1) の取得結果が x になる
TEST(SegTreeTest, ProdOfSingleElementReturnsSetValue) {
    SegTree seg(4, op_sum, 0);
    seg.set(2, 5);
    EXPECT_EQ(seg.prod(2, 3), 5);
}


// 更新すると、その要素を含む区間の結果は変わり、含まない区間の結果は変わらない
TEST(SegTreeTest, SetAffectsOnlyRangesContainingTheElement) {
    SegTree seg(4, op_sum, 0);
    seg.set(0, 1);
    seg.set(1, 2);
    seg.set(2, 3);
    seg.set(3, 4);

    // 更新前
    EXPECT_EQ(seg.prod(0, 4), 10);  // a[1] を含む
    EXPECT_EQ(seg.prod(2, 4), 7);   // a[1] を含まない
    
    
    seg.set(1, 10);

    // 更新後
    EXPECT_EQ(seg.prod(0, 4), 18);  // a[1] を含む
    EXPECT_EQ(seg.prod(2, 4), 7);   // a[1] を含まない
}

// 空区間 (l == r) では単位元が返る
TEST(SegTreeTest,ProdOfEmptyRangeReturnsIdentity){
    SegTree seg(4, op_sum, 0);
    seg.set(2,3);
    EXPECT_EQ(seg.prod(2,2), 0);
}


// 配列の長さが 2 のべき乗でなくとも正しく動く
TEST(SegTreeTest, WorksWhenSizeIsNotPowerOfTwo) {
    SegTree seg(5, op_sum, 0);
    for (int i = 0; i < 5; i++) seg.set(i, i + 1);  // a = [1, 2, 3, 4, 5]
    EXPECT_EQ(seg.prod(0, 5), 15); // a 要素の和
    EXPECT_EQ(seg.prod(3, 5), 9); // 4 + 5
}

// 演算として max を渡すと、区間の最大値が返る
int op_max(int a, int b) { return std::max(a, b); }

TEST(SegTreeTest, ProdReturnsMaxWhenOpIsMax) {
    SegTree seg(4, op_max, 0);
    seg.set(0, 3);
    seg.set(1, 1);
    seg.set(2, 4);
    seg.set(3, 1);  
    EXPECT_EQ(seg.prod(0, 4), 4);
    EXPECT_EQ(seg.prod(0, 2), 3);
    EXPECT_EQ(seg.prod(3, 4), 1);
}

// 負の値だけでも、区間の最大値が返る（max の単位元は INT_MIN）
TEST(SegTreeTest, ProdReturnsMaxOfNegativeValues) {
    SegTree seg(4, op_max, INT_MIN);
    seg.set(0, -3);
    seg.set(1, -1);
    seg.set(2, -4);
    seg.set(3, -1);  // a = [-3, -1, -4, -1]
    EXPECT_EQ(seg.prod(0, 2), -1);
    EXPECT_EQ(seg.prod(2, 3), -4);
}