#include <gtest/gtest.h>
#include <algorithm> 
#include <random>
#include <vector>
#include <iostream>
#include "SegTree.cpp"
#include "Solver.cpp"
#include "Submit-test.cpp"

using namespace std;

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



// 愚直な実装 for 文で半区間をすべて線形に調べる。
// 複数の要素を更新したあと、op(a[l], ..., a[r-1]) が返る
int naive_prod(vector<int>& a,int l, int r, int (*op)(int, int),int e){
    int acc = e;
    for(int i=l; i < r; i++){
        acc = op(acc,a[i]);
    }

    return acc;
}

// 更新と、区間取得を行い愚直な実装と結果を比較する。
void CheckAgainstNaive(int (*op)(int , int),int e){
    int n= 20; //配列の長さ
    SegTree seg(n,op,e);
    vector<int> a(n,e);

    for(int i=0;i<30;i++){
        int p = (i+20)%20;
        seg.set(p,i);
        a[p] = i;
    }

    for(int l=0;l<n;l++){
        for(int r=l+1;r<n;r++){
            EXPECT_EQ(seg.prod(l,r), naive_prod(a,l,r,op,e));
        }
    }
}


// ランダムな操作列で、愚直な実装と結果が一致する
TEST(SegTreeTest, SumMatchesNaiveOnRandomOperations) {
    CheckAgainstNaive(op_sum, 0);
}

TEST(SegTreeTest, MaxMatchesNaiveOnRandomOperations) {
    CheckAgainstNaive(op_max, INT_MIN);
}


// 構築直後は、どの区間を取得しても単位元が返る
TEST(SegTreeTest, ReturnsIdentityAfterBuildTree) {
    SegTree sum(10, op_sum, 0);
    EXPECT_EQ(sum.prod(0, 10), 0);

    SegTree mx(10, op_max, INT_MIN);
    EXPECT_EQ(mx.prod(0, 10), INT_MIN);
}


// 範囲外の p を渡すと不正な入力として扱われる
TEST(SegTreeTest,SetOutOfRangeIsRejected){
    SegTree seg(5, op_sum,0);
    EXPECT_DEATH(seg.set(-1,1), "Assertion");
    EXPECT_DEATH(seg.set(5,1), "Assertion");
}

// l > r や r > n を渡すと不正な入力として扱われる
TEST(SegTreeTest,ProdWithInvalidRangeISRejected){
    SegTree seg(5,op_sum,0);
    EXPECT_DEATH(seg.prod(1,0),"Assertion");
    EXPECT_DEATH(seg.prod(-1, 2), "Assertion");
    EXPECT_DEATH(seg.prod(0,10),"Assertion");
}

// A58 のサンプル入出力と一致する
TEST(TessokuTest, A58Sample) {
    istringstream cin("8 4\n1 3 16\n2 4 7\n1 5 13\n2 4 7\n");
    ostringstream cout;
    SolveA58(cin, cout);
    EXPECT_EQ(cout.str(), "0\n13\n");
}

// A59 のサンプル入出力と一致する
TEST(TessokuTest, A59Sample) {
    istringstream cin("8 4\n1 3 16\n1 6 24\n2 4 8\n2 1 7\n");
    ostringstream cout;
    SolveA59(cin, cout);
    EXPECT_EQ(cout.str(), "24\n40\n");
}

// A58 の提出用がサンプル入出力と一致する
TEST(TessokuTest, SubmitA58Sample){
    string exe = BuildSubmit("A58");
    ASSERT_FALSE(exe.empty()); 

    istringstream in("8 4\n1 3 16\n2 4 7\n1 5 13\n2 4 7\n");
    ostringstream out;
    Exec(exe, in, out);
    EXPECT_EQ(out.str(), "0\n13\n");    
}


// A59 の提出用がサンプル入出力と一致する
TEST(TessokuTest, SubmitA59Sample){
    string exe = BuildSubmit("A59");
    ASSERT_FALSE(exe.empty()); 

    istringstream in("8 4\n1 3 16\n1 6 24\n2 4 8\n2 1 7\n");
    ostringstream out;
    Exec(exe, in, out);
    EXPECT_EQ(out.str(), "24\n40\n");
}
