// prefix_sum.cpp が読み込む a.cpp の main をテスト用に差し替える。
#define main atcoder_template_main
#include "../lib/prefix_sum.cpp"
#undef main

void check(VL a) {
    const VL original = a;
    PrefixSum s(a);
    const ll n = original.size();
    for (ll l = 0; l <= n; ++l) {
        for (ll r = l; r <= n; ++r) {
            const ll expected = accumulate(original.begin() + l, original.begin() + r, 0LL);
            const ll actual = s.sum(l, r);
            if (actual != expected) {
                cerr << "A = ";
                for (ll x : original) cerr << x << ' ';
                cerr << "\n[" << l << ", " << r << ") expected " << expected
                     << ", got " << actual << '\n';
                exit(1);
            }
        }
    }
}

int main() {
    check({});
    check({7});
    check({3, -5, 0, 9, -1});
    check({2'000'000'000, 2'000'000'000, -3'000'000'000});
    check({-2'000'000'000, -2'000'000'000, 4'000'000'000});

    mt19937 rng(42);
    uniform_int_distribution<ll> value(-1'000'000'000, 1'000'000'000);
    for (int n = 1; n <= 50; ++n) {
        VL a(n);
        for (ll& x : a) x = value(rng);
        check(a);
    }
    cout << "PrefixSum OK\n";
}
