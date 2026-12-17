# My AtCoder Library

AtCoder 用の C++17 テンプレートと個人ライブラリです。VS Code のスニペットで必要な実装を解答ファイルに挿入し、1 ファイルで提出できます。

## 使い方

1. VS Code でリポジトリのルートを開き、[atcoder/a.cpp](atcoder/a.cpp) を解答用にコピーします。
2. `main` の直前で `ps` などの略称を入力し、補完候補からスニペットを選びます。
3. `main` に解答を書き、先頭の参照 URL を含めて提出します。

| 略称 | 実装 | 使い方 |
| --- | --- | --- |
| `ps` | [一次元累積和](atcoder/lib/prefix_sum.cpp) | `PrefixSum S(A)` で構築し、`S.sum(l, r)` で区間和を取得 |
| `ps2` | [二次元累積和](atcoder/lib/prefix_sum_2d.cpp) | `PrefixSum2D S(A)` で構築し、`S.sum(h1, w1, h2, w2)` で長方形の合計を取得 |
| `bs` | [整数の二分探索](atcoder/lib/binary_search.cpp) | `bs_max(L, R, check)` は最後の真、`bs_min(L, R, check)` は最初の真を探す |
| `comp` | [座標圧縮](atcoder/lib/compress.cpp) | `Compress C(A)` で構築し、`C.B` で圧縮後の配列を取得 |
| `inversion` | [転倒数](atcoder/lib/inversion_count.cpp) | `inversion_count(A)` で転倒数を取得。等しい値も数える場合は第 2 引数に `true` を指定 |

添字は 0 始まり、区間は半開区間 `[L, R)` です。`inversion` には座標圧縮の実装も含まれます。

### 一次元累積和の例

`ps` を展開すると、`main` の中で次のように使えます。

```cpp
VL A = {3, 1, 4, 2};
PrefixSum S(A);
cout << S.sum(1, 3) << el;  // 1 + 4 = 5
```

## テストとスニペットの更新

ローカルでは GNU C++17、[AtCoder Library](https://github.com/atcoder/ac-library)（ACL）、Python 3 を使います。`g++` から `<atcoder/all>` を読み込めるように設定して、リポジトリのルートで実行します。

```sh
python3 atcoder/tools/generate_snippets.py --test
```

[atcoder/lib](atcoder/lib) の各ファイルの `// snippet:` 行より下が展開対象です。[テスト](atcoder/tests) が通ると、[スニペットファイル](.vscode/atcoder.code-snippets) が更新されます。
