#include "../a.cpp"

// Compress C(A) で A の異なる値に小さい順に 0 から番号を付けます。
// A = {100, 30, 500, 30, 200} なら C.B は {1, 0, 3, 0, 2} です。
// 構築は O(N log N)、get は O(log N)、B[i] と逆変換と size は O(1) です。
// snippet: comp 座標圧縮  Compress C(A)  /  C.B  /  C.get(x)  /  C[i]  /  C.compress(V)

struct Compress {
    VL B;  // B[i] は構築時の A[i] の圧縮後の番号

    explicit Compress(const VL& A) : values(A) {
        sort(ALL(values));
        values.erase(unique(ALL(values)), values.end());
        B = compress(A);
    }

    ll size() const {
        return values.size();
    }

    // 小さい順に 0 から数えた番号。構築時に含まれない値は -1。
    ll get(ll x) const {
        auto it = lower_bound(ALL(values), x);
        if (it == values.end() || *it != x) return -1;
        return it - values.begin();
    }

    ll operator[](ll i) const {
        assert(0 <= i && i < size());
        return values[i];
    }

    VL compress(VL a) const {
        for (ll& x : a) x = get(x);
        return a;
    }

private:
    VL values;
};
