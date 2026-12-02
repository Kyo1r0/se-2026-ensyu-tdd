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




## 実演






## 考察


(AtCoder Libraryを使った場合との比較を議論していく。)



## 6. 参考文献
- [セグメント木 - Wikipedia](https://ja.wikipedia.org/wiki/%E3%82%BB%E3%82%B0%E3%83%A1%E3%83%B3%E3%83%88%E6%9C%A8)
- 米田優峻『競技プログラミングの鉄則 アルゴリズム力と思考力を高める77の技術』マイナビ出版, 2022年, 8.8〜8.9章（pp.324–336）
- [AtCoder 鉄則本 A58 - RMQ (Range Maximum Queries)](https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_bg)
- [AtCoder 鉄則本 A59 - RSQ (Range Sum Queries)](https://atcoder.jp/contests/tessoku-book/tasks/tessoku_book_bh)
- [Canon TDD - Kent Beck](https://newsletter.kentbeck.com/p/canon-tdd)
- 授業資料
- [AC Library Segtree](https://atcoder.github.io/ac-library/production/document_ja/segtree.html)
- [AAL Contest 001: Let's use segtree!](https://atcoder.jp/contests/aalc001/editorial/25872?lang=ja)