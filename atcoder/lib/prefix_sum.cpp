#include "../a.cpp"

// 以下の目印より下だけが提出用のスニペットに入ります。
// VL から PrefixSum S(A) で構築し、S.sum(l, r) で [l, r) の合計を ll で返します。
// snippet: ps 一次元累積和  PrefixSum S(A)  /  S.sum(l, r)  [l, r)

struct PrefixSum {
    VL s;  // s[i] は A の先頭 i 個の合計

    explicit PrefixSum(const VL& A) : s(A.size() + 1, 0) {
        rep(i, A.size()) {
            s[i + 1] = s[i] + A[i];
        }
    }

    // 0-indexed の半開区間 [l, r) の合計
    ll sum(ll l, ll r) const {
        assert(0 <= l && l <= r && r < (ll)s.size());
        return s[r] - s[l];
    }
};
