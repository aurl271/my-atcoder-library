#include "../a.cpp"

// rep(i, L, R) と同じく、L <= i < R の整数だけを check に渡します。
// L - 1 と R - (L - 1) が ll に収まる範囲で使います。
// snippet: bs 整数の二分探索 [L, R)  bs_max(L, R, check)  /  bs_min(L, R, check)

// [L, R) で true → false。最後の true の位置を返す。なければ L - 1。
template<typename F>
ll bs_max(ll L, ll R, F check) {
    assert(L <= R);
    ll left = L - 1, right = R;
    while (right - left > 1) {
        ll mid = left + (right - left) / 2;
        if (check(mid)) left = mid;
        else right = mid;
    }
    return left;
}

// [L, R) で false → true。最初の true の位置を返す。なければ R。
template<typename F>
ll bs_min(ll L, ll R, F check) {
    assert(L <= R);
    ll left = L - 1, right = R;
    while (right - left > 1) {
        ll mid = left + (right - left) / 2;
        if (check(mid)) right = mid;
        else left = mid;
    }
    return right;
}
