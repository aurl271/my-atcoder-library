#define main atcoder_template_main
#include "../lib/compress.cpp"
#undef main

void check(VL a) {
    const VL original = a;
    const Compress c(a);
    assert(a == original);
    assert(c.B.size() == a.size());
    assert(c.B == c.compress(a));

    const set<ll> distinct(ALL(a));
    assert(c.size() == (ll)distinct.size());
    ll i = 0;
    for (ll x : distinct) {
        assert(c.get(x) == i);
        assert(c[i] == x);
        ++i;
    }
    rep(j, a.size()) {
        assert(c.B[j] == c.get(a[j]));
        assert(c[c.B[j]] == a[j]);
    }
}

int main() {
    const VL a = {100, 30, 500, 30, 200};
    const Compress c(a);
    assert(c.B == VL({1, 0, 3, 0, 2}));
    assert(c.compress({500, 100, 30}) == VL({3, 1, 0}));
    assert(c.B == VL({1, 0, 3, 0, 2}));
    assert(c.get(10) == -1 && c.get(31) == -1 && c.get(501) == -1);
    assert(Compress(VL{}).get(0) == -1);

    check({});
    check({7, 7, 7});
    check({LLONG_MAX, -1, LLONG_MIN, 0, LLONG_MAX});
    mt19937 rng(42);
    uniform_int_distribution<ll> value(-10, 10);
    REP(n, 1, 100) {
        VL b(n);
        for (ll& x : b) x = value(rng);
        check(b);
    }
    cout << "Compress OK\n";
}
