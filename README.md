# 【演習】GitHubリポジトリでTDDを実演せよ


## 目的

本演習では、TDD によってセグメント木を実装する。
セグメント木は競技プログラミングで頻出のデータ構造であり、あらかじめライブラリとして用意しておくことで、限られたコンテスト時間の中で優位に立つことができる。しかし、ライブラリを本番で安心して使うには、実装が正しいことと、その仕様が使う側に分かることの両方が必要である。 

そこで本演習では、テストを先に書くことで仕様を明文化し、そのテストが通ることで実装が仕様を満たしていることを確認しながら開発を進める。これにより、正しさが保証され、かつ仕様を読み取りやすいセグメント木のクラスを作成することを目的とする。

## セグメント木 とは

競技プログラミングにおいて、セグメント木は、長さ n の配列に対して、次の操作を以下の計算量で行うことができる二分木のデータ構造である。

- 構築 O(n)
- 一点更新 O(log n)
- 区間取得 O(log n)

セグメント木は完全二分木であるため、配列を用いて実装されることが多い。このとき、ノード i の子はノード 2i と 2i+1 となり、木を配列で表すことができる。
また、区間に対する演算がモノイドであれば、総和・最大値・最小値などの様々な演算に対して、このデータ構造を用いることができる。

この汎用性と計算量を抑えることができる点が、競技プログラミングにおいて多く用いられる理由である。


## TDD とは

TDD(テスト駆動開発)とは、KENT BECKが考案したソフトウェアの開発手法である。
1つテストを書いてからそれを通す実装を行い、それを繰り返すことが特徴である。
このとき、テストを最初にすべてまとめて書くのではないという点が重要である。

次の手順に従って開発を行う。

1. テストシナリオを作成する
2. シナリオの中の1つだけ選び、実際に動く自動テストにする
3. テストに合格するような実装を行う
4. 必要に応じてリファクタリングを行う
5. リストが空になるまで 2 に戻る。



## 実演

### 作りたいもの

競技プログラミングで使い回すことができるセグメント木のクラスを実装する。
具体的には、演算部分を差し替えるだけで、A58 のような区間の最大値と、A59 のような区間の和の両方を求められるようにする。

本演習では、鉄則本の A58・A59 の解答プログラムを参考にしつつ、演算と木の単位元をを外から渡せる一般的なセグメント木にする。

そのために、次のような環境で実装する。

- 実装：SegTree.cpp
- テスト：SegTree-test.cpp
- テスト自動化：GoogleTest


各シナリオを1つずつテストにして実装を進める。

### GoogleTest


GoogleTest とは、C++ でテストを自動で行うことができるフレームワークである。
始めにmakefile によってビルドを行い、それを実行することでテストすることができる。

また、Google Test では次のようなマクロを使うことでテストを作ることができる。

```C++
TEST(TestSuiteName, TestName) {
  int a = 1;
  int b = 2;
  EXPECT_EQ(a+b,2);
}
```

`TEST` は、自動化したいテストの1つの単位である。`TestSuiteName` ではテストのグループのようなものの設定ができる。
`TestName` ではそのグループのなかで、どのような名前のテストなのかを指定することができる。
`{}` の中で、テストしたいメソッドを動かし、 Assetion を行う。


本演習では、 GoogleTest の中で次の Assertions を利用した。

#### EXPECT_EQ

`EXPECT_EQ(val1, val2)` と書くことで、 `val1 == val2` であることを確認する。

#### ASSERT_FALSE

ASSERT_FALSE(condition) では、 condition が false であることを確認する。

#### EXPECT_DEATH

`EXPECT_DEATH(statement, matcher)` は、異常終了することを確認する。
`satement` が `matcher` になっているかを見る。
例えば、契約を書いたとき、契約違反をしたときに、正しくプログラムが停止するかのテストを行うことができる。

### 利用した C++ の class や 関数

プログラムの実装やテストを作成するうえで利用した、C++が提供しているクラスを抜粋して説明する。


#### iostream

標準入出力を提供するクラスである。
`cin` や `cout` がそれに該当する。
本レポートでも、これらを用いた。
競技プログラミングにおいても、標準入力出力での入出力であることが求められるためである。

##### 具体例

次のプログラムでは、標準入力によって整数 `a`, `b` を受け取り、
2倍したものを標準出力として出力する。

```C++
#include <iostream>

int main(){
    int a,b;
    std::cin >> a >> b;
    std::cout << 2*a << " " << 2*b << "\n";
    return 0;
}


```


#### fstream

ファイル操作を取り扱うクラスである。
提出するファイルを実行するときに、入出力ファイルを作成するために利用した。

##### 具体例

次のプログラムは、`ifstram`と`ofstream`を用いて、文字列を指定したファイルに保存し、そのファイルを読み込んで標準出力をするプログラムである。


```C++
#include <fstream>
#include <iostream>
#include <string>


int main(){

    {
        std::ofstream greet("hello.txt");

        
        std::string h = "hello ";
        std::string w = "world\n";

        greet << h + w;
    }

    std::ifstream open("hello.txt");
    std::cout << open.rdbuf() << "Software Engineering" << std::endl;
}
```

`{}`は、デススタというオブジェクトを破壊する書き方である。
これを用いることででくくった範囲では、書き出しを行っていることが明示的に理解することができる。
このほかに、`close()`を呼び出してファイルを閉じるという書き方もある。

### system

引数で与えた文字列を、呼び出し元の環境で実行することできる。
本演習では、提出するファイルを実行して動作を確認するテストを行うために利用した。






### テストシナリオ

構築
- [✓] 構築直後は、どの区間を取得しても単位元が返る

一点更新
- [✓] a[p] を x に更新すると、区間 [p, p+1) の取得結果が x になる
- [✓] 更新すると、その要素を含む区間の結果は変わり、含まない区間の結果は変わらない
- [✓] 範囲外の p を渡すと不正な入力として扱われる

区間取得
- [✓] 複数の要素を更新したあと、op(a[l], ..., a[r-1]) が返る
- [✓] 空区間 (l == r) では単位元が返る
- [✓] 配列の長さが 2 のべき乗でなくとも正しく動く
- [✓] l > r や r > n を渡すと不正な入力として扱われる

演算の差し替え
- [✓] op に max を渡すと、区間の最大値が返る
- [✓] 負の値だけでも、区間の最大値が求まる

正しさの検証
- [✓] 愚直な実装と結果が一致する
- [✓] A58・A59 のサンプル入出力と一致する
- [✓] 提出用に1ファイルにまとめたコードが、A58・A59 のサンプルと一致する

### テストシナリオ外の確認
- [✓] A58 に提出して AC する（提出 URL:https://atcoder.jp/contests/tessoku-book/submissions/81475294）
- [✓] A59 に提出して AC する（提出 URL:https://atcoder.jp/contests/tessoku-book/submissions/81475300）


## 考察


(AtCoder Libraryを使った場合との比較を議論していく。)



## 6. 参考文献
- [セグメント木 - Wikipedia](https://ja.wikipedia.org/wiki/%E3%82%BB%E3%82%B0%E3%83%A1%E3%83%B3%E3%83%88%E6%9C%A8)
- 米田優峻『競技プログラミングの鉄則 アルゴリズム力と思考力を高める77の技術』マイナビ出版, 2022年, 8.8〜8.9章（pp.324–336）
- [AtCoder 鉄則本 A58 - RMQ (Range Maximum Queries)](https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_bf)
- [AtCoder 鉄則本 A59 - RSQ (Range Sum Queries)](https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_bg)
- [Canon TDD - Kent Beck](https://newsletter.kentbeck.com/p/canon-tdd)
- 授業資料
- [AC Library Segtree](https://atcoder.github.io/ac-library/production/document_ja/segtree.html)
- [AAL Contest 001: Let's use segtree!](https://atcoder.jp/contests/aalc001/editorial/25872?lang=ja)
- https://github.com/E869120/kyopro-tessoku/blob/main/codes/cpp/chap08/answer_A58.cpp
- https://github.com/E869120/kyopro-tessoku/blob/main/codes/cpp/chap08/answer_A59.cpp
- https://github.com/google/googletest
- https://google.github.io/googletest/
- https://cpprefjp.github.io/reference/iostream.html
- https://cpprefjp.github.io/reference/fstream.html
- https://cpprefjp.github.io/reference/fstream/basic_filebuf/op_destructor.html
- https://cpprefjp.github.io/reference/cstdlib/system.html
- https://google.github.io/googletest/reference/assertions.html



