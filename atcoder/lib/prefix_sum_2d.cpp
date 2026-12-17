#include "../a.cpp"

// H 行 W 列の VVL A から PrefixSum2D S(A) を O(HW) で構築します。
// S.sum(h1, w1, h2, w2) で行 [h1, h2)、列 [w1, w2) の合計を O(1) で求めます。
// 各累積和と sum の結果が ll に収まることを前提に、途中の加減算は __int128 で行います。
// 添字は 0 始まり。0 <= h1 <= h2 <= H、0 <= w1 <= w2 <= W。空の長方形の合計は 0。
// S.sum(0, 0, H, W) は全体の合計、S.sum(h, w, h + 1, w + 1) は A[h][w]。
// 以下の目印より下だけが提出用のスニペットに入ります。
// snippet: ps2 二次元累積和  PrefixSum2D S(A)  /  S.sum(h1, w1, h2, w2)

struct PrefixSum2D {
    VVL s;  // s[h][w] は先頭 h 行と先頭 w 列が重なる長方形の合計
    ll H, W;

    explicit PrefixSum2D(const VVL& A) {
        H = A.size();
        W = A.empty() ? 0 : A[0].size();
        s.assign(H + 1, VL(W + 1, 0));

        REP(h, 1, H) {
            assert((ll)A[h - 1].size() == W);
            REP(w, 1, W) {
                const __int128 value = (__int128)s[h - 1][w] + s[h][w - 1]
                                     - s[h - 1][w - 1] + A[h - 1][w - 1];
                assert(LLONG_MIN <= value && value <= LLONG_MAX);
                s[h][w] = (ll)value;
            }
        }
    }

    // 0-indexed の半開区間 [h1, h2) × [w1, w2) の合計
    ll sum(ll h1, ll w1, ll h2, ll w2) const {
        assert(in_grid(h1, w1, H + 1, W + 1) && in_grid(h2, w2, H + 1, W + 1));
        assert(h1 <= h2 && w1 <= w2);
        const __int128 value = (__int128)s[h2][w2] - s[h1][w2] - s[h2][w1] + s[h1][w1];
        assert(LLONG_MIN <= value && value <= LLONG_MAX);
        return (ll)value;
    }
};
