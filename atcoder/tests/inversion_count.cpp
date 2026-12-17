#define main atcoder_template_main
#include "../lib/inversion_count.cpp"
#undef main

void check(const VL& a) {
    ll strict = 0, with_equal = 0;
    rep(i, a.size()) rep(j, i + 1, a.size()) {
        strict += a[i] > a[j];
        with_equal += a[i] >= a[j];
    }
    assert(inversion_count(a) == strict);
    assert(inversion_count(a, true) == with_equal);
}

int main() {
    check({3, 1, 2, 1});
    check({LLONG_MAX, LLONG_MIN, 0, LLONG_MIN, LLONG_MAX, -7});

    // 長さ 0～8 で各要素が -1, 0, 1 の配列をすべて調べる。
    ll patterns = 1;
    REP(n, 0, 8) {
        rep(mask, patterns) {
            VL a(n);
            ll value = mask;
            for (ll& x : a) {
                x = value % 3 - 1;
                value /= 3;
            }
            check(a);
        }
        patterns *= 3;
    }

    VL a(100000);
    iota(a.rbegin(), a.rend(), 0LL);
    assert(inversion_count(a) == 4'999'950'000LL);
    fill(ALL(a), -10);
    assert(inversion_count(a) == 0);
    assert(inversion_count(a, true) == 4'999'950'000LL);
    cout << "Inversion count OK\n";
}
