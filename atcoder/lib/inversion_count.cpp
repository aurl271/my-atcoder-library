#include "compress.cpp"

// i < j かつ A[i] > A[j] となる添字の組 (i, j) の個数を返します。
// include_equal が true なら A[i] == A[j] の組も数えます。
// A = {3, 1, 2, 1} なら通常は 4、同じ値も含めると 5 です。計算量は O(N log N)。
// snippet: inversion 転倒数  inversion_count(A, include_equal = false)

ll inversion_count(const VL& A, bool include_equal = false) {
    const Compress C(A);
    fenwick_tree<ll> fw(C.size());
    ll cnt = 0;
    for (ll rank : C.B) {
        // 順位を反転し、[0, idx) で今の値より大きい値を数える。
        ll idx = C.size() - 1 - rank;
        cnt += fw.sum(0, idx + include_equal);
        fw.add(idx, 1);
    }
    return cnt;
}
