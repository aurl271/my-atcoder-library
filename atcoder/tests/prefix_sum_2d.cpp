#define main atcoder_template_main
#include "../lib/prefix_sum_2d.cpp"
#undef main

void check(const VVL& a) {
    const PrefixSum2D s(a);
    const ll H = a.size(), W = a.empty() ? 0 : a[0].size();
    REP(h1, 0, H) REP(w1, 0, W) {
        REP(h2, h1, H) REP(w2, w1, W) {
            __int128 expected = 0;
            rep(h, h1, h2) rep(w, w1, w2) expected += a[h][w];
            const ll actual = s.sum(h1, w1, h2, w2);
            if (actual != expected) {
                cerr << "sum(" << h1 << ", " << w1 << ", " << h2 << ", " << w2
                     << ") expected " << (ll)expected << ", got " << actual << '\n';
                exit(1);
            }
        }
    }
}

int main() {
    check({});
    check({{}, {}});
    check({{3, 2, 1}, {0, -100, 2}});
    check({{2'000'000'000, 2'000'000'000}, {3'000'000'000, -1}});
    // 合計は ll に収まっても、途中で同じマスを二重に足し引きする場合がある。
    check({{5'000'000'000'000'000'000LL, 0}, {0, 0}});
    check({{LLONG_MIN}});
    check({{LLONG_MAX, LLONG_MIN}});

    mt19937_64 rng(1234);
    uniform_int_distribution<ll> value(-1'000'000'000, 1'000'000'000);
    REP(h, 1, 8) REP(w, 0, 8) {
        rep(k, 5) {
            VVL a(h, VL(w));
            for (auto& row : a) for (ll& x : row) x = value(rng);
            check(a);
        }
    }
    cout << "PrefixSum2D OK\n";
}
