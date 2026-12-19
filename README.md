# 【演習】GitHubリポジトリでTDDを実演せよ


## 目的

本演習では、TDD によってセグメント木を実装する。
セグメント木は競技プログラミングで頻出のデータ構造であり、あらかじめライブラリとして用意しておくことで、限られたコンテスト時間の中で優位に立つことができる。しかし、ライブラリを本番で安心して使うには、実装が正しいことと、その仕様が使う側に分かることの両方が必要である。 

そこで本演習では、テストを先に書くことで仕様を明文化し、そのテストが通ることで実装が仕様を満たしていることを確認しながら開発を進める。これにより、仕様を読み取りやすく、正しさが保証されるようなセグメント木のクラスを作成することを目的とする。

## セグメント木 とは

競技プログラミングにおいて、セグメント木は、長さ n の配列に対して、次の操作を以下の計算量で行うことができる二分木のデータ構造である。

- 構築 O(n)
- 一点更新 O(log n)
- 区間取得 O(log n)

セグメント木は完全二分木であるため、配列を用いて実装されることが多い。このとき、ノード i の子はノード 2i と 2i+1 となり、木を配列で表すことができる。
また、区間に対する演算がモノイドであれば、総和・最大値・最小値などの様々な演算に対して、このデータ構造を用いることができる。

この計算量を抑られることや汎用性がある点が、競技プログラミングにおいて多く用いられる理由である。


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

本演習では、『競技プログラミングの鉄則 アルゴリズム力と思考力を高める77の技術』に掲載されている解答プログラムである A58.cpp や A59.cpp を参考にした。
そして、演算と木の単位元をを外から渡せる一般的なセグメント木にする。

また、次のような環境で実装する。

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
`val1`, `val2` には値が入る。

#### ASSERT_FALSE

`ASSERT_FALSE(condition)` と書く。`condition`にはブーリアンが入る。 condition が false であることを確認する。

#### EXPECT_DEATH

`EXPECT_DEATH(statement, matcher)` の `statement` には、値が入り、`matcher`には、状態が入る、異常終了することを確認するために利用する。

例えば、表明を違反をしたときに、正しくプログラムが停止するかのテストを行うことができる。

```C++
EXPECT_DEATH(seg.set(5,1), "Assertion");
```
不正な入力に対して、`"Assertion"` をだすかを確かめている。

### 利用した C++ の class や 関数

プログラムの実装やテストを作成するうえで利用した、C++が提供しているヘッダを抜粋して説明する。


#### iostream

標準入出力をしたいときに用いるヘッダである。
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

実行例
```
$ ./a.out
6 10
12 20
```

#### fstream

ファイル操作を取り扱うときに用いるヘッダである。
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

実行例
```
$ ./a.out
hello world
Software Engineering
$ cat hello.txt
hello world
```


`{}` は、デストラクタというオブジェクトを破壊するときにつかう書き方である。
`{}` でくくった範囲では、書き出しを行っている。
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
- [✓] A58 に提出して AC する（提出 URL:https://atcoder.jp/contests/tessoku-book/submissions/81475294 ）
- [✓] A59 に提出して AC する（提出 URL:https://atcoder.jp/contests/tessoku-book/submissions/81475300 ）


## 考察

### 正しさが保証されやすいか

正しさの保証は、作成したセグメント木クラスを利用したプログラムが正解として通過している以上、問題ないといえる。しかし、これは AC がジャッジ側のテストに通ったことを示すだけで、自分のテストが保証したことにはならないため、若干ずるい。さらに、この確認はテストシナリオにはないため TDD として検証されたとは言えない。したがって、サンプル入出力で一致していることや、範囲外の入力は受け付けないという点で保証されている。

また、初めは、そのプログラムを提出して、AC(正解)を得るというシナリオがあったが、自動で提出して正解を確認するという実装は思いつかなかったため、テストシナリオの対象からは外し、シナリオ外の確認とした。代わりに、提出用ファイルをビルドして、サンプルの入出力と一致するところまでは、自動テストにしている。一方で、https://github.com/Tatamo/atcoder-cli というものを使えば、提出まで自動化できる可能性がある。ただし、提出まで自動化できたとしても、手元でサンプルが合っているかを確かめられるため、自作のテストの価値は残る。提出は、結果が返るまで待つ必要があり、失敗したときも、WA(不正解)や TLE(実行時間制限の超過)と分かるだけで、どこが違うのかは分からない。一方、手元のテストは、すぐに結果が出て、期待した値と実際の値の違いも見える。

テストシナリオで書いたものは満たしていることは分かるが、計算量の検証はできていない。これは、例えば、再帰関数の呼び出し回数を数えるなどによって行うことができるだろう。

以上から、範囲外の入力や、ある程度の操作が一致を確認できた。一方で、実際に提出することと、計算量の確認はできなかった。

### 仕様を読み取りやすいか

テストシナリオにあることで、何ができるのかと、それに対応するテストが存在することは、仕様を読み取りやすいことを示している。
また、仕様が増えたとしても、既存のテストに付け加えればよいので、仕様の追加には強い。

テストコードだけでなく、テストシナリオが存在することが読み取りやすくしている。
TDD は、よく「いきなりコードを書き始めて、終わりが分からない」と批判される。
Kent Beck は、この批判に対して、"You'll never know when you're done." と、原因は最初にテストリストを作る段階が見落とされているためであると指摘している。
テストリストがあれば、リストの項目が全部済んだところが終わりになる。
実際に今回も、リストに ✓ を付けたり、見送りの理由を書いたりすることで、区切りをつけることができた。




### ACL と比べてどうか

ACL とは AtCoder Library のことで、ヘッダとして読み込むと使えるライブラリである。
ACL にも[セグメント木](https://github.com/atcoder/ac-library/blob/master/atcoder/segtree.hpp)があり、[そのユニットテスト](https://github.com/atcoder/ac-library/blob/master/test/unittest/segtree_test.cpp)と本演習のテストを比べた。

共通するテストとして、「愚直な実装とセグメント木が一致する」というのがあるため、それで比較を行う。
ACLの場合おそらく、アルゴリズムの定義を仕様として作っていてテストを検証として使っている。
一方で本演習の場合、テストシナリオを書いてそれを仕様としながらそのテストを書き実装している。

変更に強いのは、演習の場合だと考えられる。なぜなら、そのTDD のやりかたにしたがってやれば、その新たにテストをつくって、それを通過するように実装を行えばよいためである。
一方で、ACL の場合は、そのような手順はリポジトリを観察する範囲では確認するこができない。

### テストの範囲について

今回のテストシナリオでは、system()関数を用いることで、
file操作や、プログラムの実行ができるようになる。

プログラムのテストというと、そのプログラム上でのメモリ操作のみで行うものだと思われがちであるが、
むしろ、それを超えて検証できる点に優位さがあるといえる。

例えば、


```C++
// A59 のサンプル入出力と一致する
TEST(TessokuTest, A59Sample) {
    istringstream in("8 4\n1 3 16\n1 6 24\n2 4 8\n2 1 7\n");
    ostringstream out;
    SolveA59(in, out);
    EXPECT_EQ(out.str(), "24\n40\n");
}
```

```C++
// A59 の提出用がサンプル入出力と一致する
TEST(TessokuTest, SubmitA59Sample){
    string exe = BuildSubmit("A59");
    ASSERT_FALSE(exe.empty()); 

    istringstream in("8 4\n1 3 16\n1 6 24\n2 4 8\n2 1 7\n");
    ostringstream out;
    Exec(exe, in, out);
    EXPECT_EQ(out.str(), "24\n40\n");
}

```

この2つのテストは、同じA59のサンプルの入出力と一致するかをたしかめている。
前者は、純粋に、セグメント木が正しく操作できるかに注目しているのに対して、
後者のテストでは、その上で提出用のプログラムが作成できて正しく実行できたかまでを検証している。




## ディレクトリ構成

ディレクトリ構成はつぎのようになった。

```
.
├── A58.cpp  参考にしたプログラム
├── A59.cpp  参考にしたプログラム(その2)
├── CMakeLists.txt GoogleTestのビルド設定ファイル
├── README.md レポート本文
├── SegTree-test.cpp テストコード
├── SegTree.cpp セグメント木クラス本体(テスト対象)
├── Solver.cpp テスト自動化するために作成したプログラム(セグメント木のクラスが入出力をいれても動くかのテストをするための補助プログラム)
├── Submit-test.cpp テスト自動化するために作成したプログラム(実際の提出用のプログラムを作成できて、実行できるかのテストをするための補助プログラム)
├── build (ディレクトリ) ignore されている。
├── input.txt   テスト実行時に生成される(プログラムの入出力としてつかう)
├── make-submit.sh テスト実行時に実行される(作成したセグメント木のクラスから提出用プログラムを作る)
├── output.txt  テスト実行時に生成される(プログラムの入出力としてつかう)
├── submit-A58　テスト実行時に生成される(実行ファイル)
├── submit-A58.cpp テスト実行時に生成される(提出用サイトに提出するプログラム)
├── submit-A59  テスト実行時に生成される(実行ファイル)
└── submit-A59.cpp テスト実行時に生成される(提出用サイトに提出するプログラム)

1 directory, 15 files
```



## 6. 参考文献
- [セグメント木 - Wikipedia](https://ja.wikipedia.org/wiki/%E3%82%BB%E3%82%B0%E3%83%A1%E3%83%B3%E3%83%88%E6%9C%A8)
- 米田優峻『競技プログラミングの鉄則 アルゴリズム力と思考力を高める77の技術』マイナビ出版, 2022年, 8.8〜8.9章（pp.324–336）
- [AtCoder 鉄則本 A58 - RMQ (Range Maximum Queries)](https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_bf)
- [AtCoder 鉄則本 A59 - RSQ (Range Sum Queries)](https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_bg)
- [Canon TDD - Kent Beck](https://newsletter.kentbeck.com/p/canon-tdd)
- 授業資料
- [AC Library Segtree](https://atcoder.github.io/ac-library/production/document_ja/segtree.html)
- [AAL Contest 001: Let's use segtree!](https://atcoder.jp/contests/aalc001/editorial/25872?lang=ja)
- [鉄則本 解答コード answer_A58.cpp - GitHub](https://github.com/E869120/kyopro-tessoku/blob/main/codes/cpp/chap08/answer_A58.cpp)
- [鉄則本 解答コード answer_A59.cpp - GitHub](https://github.com/E869120/kyopro-tessoku/blob/main/codes/cpp/chap08/answer_A59.cpp)
- [google/googletest - GitHub](https://github.com/google/googletest)
- [GoogleTest User's Guide](https://google.github.io/googletest/)
- [iostream - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/reference/iostream.html)
- [fstream - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/reference/fstream.html)
- [basic_filebuf::デストラクタ - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/reference/fstream/basic_filebuf/op_destructor.html)
- [system - cpprefjp C++日本語リファレンス](https://cpprefjp.github.io/reference/cstdlib/system.html)
- [Assertions Reference - GoogleTest](https://google.github.io/googletest/reference/assertions.html)
- [Atcoder library](https://github.com/atcoder/ac-library)



# おまけ

## 感想

この演習で一番おもしろかったのは、テストの捉え方が変わったことである。
「テスト」はメモリ上で関数を呼んで結果を比べるものだと思い込んでいたが、提出用コードを実際にコンパイルして実行し、標準入出力で検証するテストも、同じ自動化されたテストとして書けた。
言われてみれば当たり前だが、自分で書いて動かすまで、その発想は出てこなかった。

こうした「動かして確かめる」系のテストの発想は、API 通信の検証に使えそうなので web 開発で役に立ちそうである。
単純なテーマで、このようなテストを思いついて試せたことが、良い演習だったと思う。