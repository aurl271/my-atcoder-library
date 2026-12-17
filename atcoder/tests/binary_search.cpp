#define main atcoder_template_main
#include "../lib/binary_search.cpp"
#undef main

void check_range(ll L, ll R) {
    // 全て false、全て true も含め、切り替わる位置を一つずつ動かす。
    for (ll k = L; ; ++k) {
        ll last = bs_max(L, R, [&](ll x) {
            assert(L <= x && x < R);
            return x < k;
        });
        ll first = bs_min(L, R, [&](ll x) {
            assert(L <= x && x < R);
            return x >= k;
        });
        assert(last == k - 1);
        assert(first == k);
        if (k == R) break;  // R が LLONG_MAX のときも k を増やしすぎない。
    }
}

int main() {
    check_range(0, 0);
    check_range(5, 5);
    check_range(5, 6);
    check_range(-10, -1);
    check_range(-10, 10);
    check_range(0, 100);
    check_range(LLONG_MAX - 100, LLONG_MAX);
    check_range(LLONG_MIN + 1, LLONG_MIN + 100);

    const VL a = {1, 4, 4, 9};
    assert(bs_min(0, a.size(), [&](ll i) { return a[i] >= 4; }) == 1);
    assert(bs_max(0, a.size(), [&](ll i) { return a[i] <= 4; }) == 2);
    assert(bs_min(0, a.size(), [&](ll i) { return a[i] > 9; }) == 4);
    assert(bs_max(0, a.size(), [&](ll i) { return a[i] < 1; }) == -1);
    cout << "Binary search OK\n";
}
