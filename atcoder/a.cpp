// https://github.com/aurl271/my-atcoder-library
#include <bits/stdc++.h>
using namespace std;
#if __has_include(<atcoder/all>)
#include <atcoder/all>
using namespace atcoder;
#endif

using ll = long long;
using ull = unsigned long long;
using db = double;
using pll = pair<ll,ll>;
using VL = vector<long long>;
using VS = vector<string>;
using VPLL = vector<pair<long long,long long>>;
using VVL = vector<vector<long long>>;
using Fp = atcoder::modint998244353;
using VVS = vector<VS>;
using VVVL = vector<VVL>;

#define rep3(i, x, limit) for (long long i = (long long)(x); i < (long long)(limit); i++)
#define rep2(i, limit) rep3(i, 0, limit)
#define rep_select(_1, _2, _3, name, ...) name
#define rep(...) rep_select(__VA_ARGS__, rep3, rep2)(__VA_ARGS__)
#define REP(i, x, limit) for (long long i = (long long)x; i <= (long long)limit; i++)
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define ALL(x) x.begin(), x.end()
#define RALL(x) x.rbegin(), x.rend()
#define el '\n'
#define spa " "
#define Yes cout << "Yes" << el
#define No cout << "No" << el
#define YES cout << "YES" << el
#define NO cout << "NO" << el
#define eps (1e-10)
#define Equals(a,b) (fabs((a) - (b)) < eps )
#define debug(x) cerr << #x << " = " << x << el

constexpr int INF = 1001001001;
constexpr ll LINF = 1001001001001001001ll;
constexpr ll DX[] = {1, 0, -1, 0};
constexpr ll DY[] = {0, 1, 0, -1};
constexpr pll DXY[] = {pll(1,0),pll(-1,0),pll(0,1),pll(0,-1)};

constexpr bool in_grid(ll x, ll y, ll H, ll W) {
    return 0 <= x && x < H && 0 <= y && y < W;
}

constexpr bool in_grid(pll p, ll H, ll W) {
    return in_grid(p.first, p.second, H, W);
}

template < typename T >
inline istream& operator>>( istream &s, vector< T > &v )
{
	for ( T &t : v )
	{
		s >> t;
	}
	return s;
}

pll operator+(const pll& a, const pll& b) {
    return {a.first + b.first, a.second + b.second};
}

struct Adj4 {
    pll cells[size(DXY)];
    ll n = 0;

    Adj4(pll p, ll H, ll W) {
        for (pll d : DXY) {
            pll q = p + d;
            if (in_grid(q, H, W)) cells[n++] = q;
        }
    }
    Adj4(ll x, ll y, ll H, ll W) : Adj4({x, y}, H, W) {}

    const pll* begin() const { return cells; }
    const pll* end() const { return cells + n; }
};

// rep4(x, y, H, W) または rep4(p, H, W) で盤面内の上下左右を (nx, ny) に取り出す。
#define rep4(...) for (auto [nx, ny] : Adj4(__VA_ARGS__))

void YesNo(bool isok){
    if(isok) Yes;
    else No;
}

void YESNO(bool isok){
    if(isok) YES;
    else NO;
}

template<typename T1, typename T2> inline bool chmax(T1 &a, T2 b) {
    bool compare = a < b;
    if(compare) a = b;
    return compare;
}
template<typename T1, typename T2> inline bool chmin(T1 &a, T2 b) {
    bool compare = a > b;
    if(compare) a = b;
    return compare;
}

// 組み合わせの数を求める。答えが ll に収まる範囲で使う。
constexpr ll comb(ll n, ll k) {
    if (k < 0 || k > n) return 0;
    k = min(k, n - k);
    ll res = 1;
    REP(i, 1, k) {
        res = (ll)((__int128)res * (n - i + 1) / i);
    }
    return res;
}

constexpr ll comb2(ll n) {
    if (n < 2) return 0;
    return (ll)((__int128)n * (n - 1) / 2);
}

template<typename T> inline void print_vec(const vector<T> &v, bool split_line=false){
    for(int i=0;i < v.size();i++){
        cout << v[i] << " \n"[split_line || i+1==(int)v.size()];
    }
}

void in_impl(){};
template < typename T, typename... TS >
void in_impl( T &head, TS &... tail )
{
	cin >> head;
	in_impl( tail ... );
}
#define IN( T, ... ) T __VA_ARGS__; in_impl( __VA_ARGS__ );
#define INV(T, name, ...) T name(__VA_ARGS__); cin >> name

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    return 0;
}
