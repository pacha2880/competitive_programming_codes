#include <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// #include <ext/rope>
#define int ll
#define mp				make_pair
#define pb				push_back
#define all(a)			(a).begin(), (a).end()
#define sz(a)			(int)a.size()
#define eq(a, b)     	(fabs(a - b) < EPS)
#define md(a, b)		((a) % b + b) % b
#define mod(a)			md(a, MOD)
#define _max(a, b) ((a) > (b) ? (a) : (b))
#define srt(a)			sort(all(a))
#define mem(a, h)		memset(a, (h), sizeof(a))
#define f 				first
#define s 				second
#define forn(i, n)			for(int i = 0; i < n; i++)
#define fore(i, b, e)	for(int i = b; i < e; i++)
#define forev(i, b, e)	for(int i = b; i > e; i--)
#define forg(i, b, e, m)	for(int i = b; i < e; i+=m)
#define index	int mid = (b + e) / 2, l = node * 2 + 1, r = l + 1;
#define DBG(x) cerr<<#x<<" = "<<(x)<<endl
#define RAYA cout<<"=============================="<<'\n'
// int in(){int r=0,c;for(c=getchar();c<=32;c=getchar());if(c=='-') return -in();for(;c>32;r=(r<<1)+(r<<3)+c-'0',c=getchar());return r;}


using namespace std;
// using namespace __gnu_pbds;
// using namespace __gnu_cxx;

// #pragma GCC optimization ("O2")
// #pragma GCC optimize("Ofast") si el O3 no da
// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

typedef long long 		ll;
typedef long double ld;	
typedef unsigned long long 		ull;
typedef pair<int, int>  ii;
typedef pair<pair<int, int>, int> iii;
typedef vector<int>     vi;
typedef vector<ii>      vii;
typedef vector<ll>      vll;
typedef vector<vector<int>> mat;
// typedef tree<int,null_type,less<int>,rb_tree_tag,tree_order_statistics_node_update> ordered_set;
// find_by_order kth largest  order_of_key <
// mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
// rng
const int tam = 200010;
const int MOD = 1000000007;
const int MOD1 = 998244353;
const double DINF=1e100;
const double EPS = 1e-9;
const double PI = acos(-1);struct point
{
	ll x, y, id, add, tip;
	point() {}
	point(ll x, ll y): x(x), y(y) {}
	point operator -(point p) {return point(x - p.x, y - p.y);}
	point operator +(point p) {return point(x + p.x, y + p.y);}
	ll sq() {return x * x + y * y;}
	double abs() {return sqrt(sq());}
	ll operator ^(point p) {return x * p.y - y * p.x;}
  	ll operator *(point p) {return x * p.x + y * p.y;}
  	point operator *(ll a) {return point(x * a, y * a);}
	bool operator <(const point& p) const {return x == p.x ? y < p.y : x < p.x;}
	bool left(point a, point b) {return ((b - a) ^ (*this - a)) >= 0;}
	ostream& operator<<(ostream& os) {
		return os << "("<< x << "," << y << ")";
	}

};
bool  cmp ( point &a,  point &b){
     auto half = [](const point& p) {
        return p.y > 0 || (p.y == 0 && p.x >= 0) ? 0 : 1;
    };

    if (half(a) != half(b))
        return half(a) < half(b);

    return (a^b) > 0;
}
// int in[4][tam]; 
signed main()
{
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	// freopen("asd.txt", "r", stdin);
	// freopen("qwe.txt", "w", stdout); 
	int t;
    cin>>t;
    auto rot = [](point &a){
        swap(a.y, a.x);
        a.x = -a.x;
    };
    fore(ca, 0, t){
        int n;
        cin>>n;
        // if(ca == 2944 && t == 4980)
        //     cout<<n<<'\n';
        vector<point> pupi;
        int reso = 0;
        fore(i, 0, n){
            point a, b;
            cin>>a.x>>a.y>>b.x>>b.y;
            int c;
            cin>>c;
            // if(ca == 2944 && t == 4980)
            //     cout<<a.x<<' '<<a.y<<' '<<b.x<<' '<<b.y<<' '<<c<<'\n';
            if((b ^ a) == 0) {
                // cout<<i<<"asdfasdf\n";
                reso++;
                continue;
            }
            if((b ^ a) > 0)
                swap(a, b);
            a.id = i;
            a.add = c;
            b.id = i;
            b.add = -c;
            fore(j, 0, 4){
                a.tip = j;
                b.tip = j;
                // cout<<a.id<<' '<<b.id<<'\n';
                pupi.pb(a);
                pupi.pb(b);
                rot(a), rot(b);
            }
        }
        sort(all(pupi), cmp);
        // fore(i, 0, 8 * n)
        //     cout<<pupi[i].x<<' '<<pupi[i].y<<'\n';
        int m = sz(pupi);
        fore(i, 0, m)
            pupi.pb(pupi[i]);
        int res = -1;
        int iniciados = 4 * (n - reso);
        int cona = 0, conb = 0;
        vi esta(n);
        // cout<<sz(pupi)<<'\n';
        vi ini(n);
        mat in(4, vi(n));
        int bloco = 0;
        if(pupi.empty()){
            cout<<"0\n";
            continue;
        }
        fore(i, 0, sz(pupi)) {
            auto &cat = pupi[i];
            // cout<<cat.id<<'\n';
            if(cat.add > 0 && !in[cat.tip][cat.id])
                in[cat.tip][cat.id] = 1, iniciados--;
            if((cat.tip & 1)){
                if (cat.add > 0){
                    conb += cat.add, ini[cat.id]++;
                    if(ini[cat.id] == 2)
                        bloco++;
                }
                else if(in[cat.tip][cat.id]){
                    conb += cat.add, ini[cat.id]--;
                    if(ini[cat.id] == 1)
                        bloco--;
                }
            }
            
            if(!(cat.tip & 1)){
                if (cat.add > 0){
                    cona += cat.add, ini[cat.id]++;
                    if(ini[cat.id] == 2)
                        bloco++;
                }
                else if(in[cat.tip][cat.id]){
                    cona += cat.add, ini[cat.id]--;
                    if(ini[cat.id] == 1)
                        bloco--;
                }
            }
            // cout<<ini[cat.id]<<'\n';
            // cout<<iniciados<<'\n'<<cona<<' '<<conb<<' '<<bloco<<'\n';
            // cout<<cat.x<<' '<<cat.y<<' '<<cat.tip<<' '<<cat.add<<' '<<cat.id<<'\n';
            if(i < sz(pupi) && (cat ^ pupi[i + 1]) == 0)
            continue;
            if(iniciados == 0 && bloco == 0)
                res = max(res, cona + conb);
        }
        // if(t != 4980)
        cout<<res<<'\n';
    }
	return 0;
}
// Se vuelve más fácil,
// cada día es un poco más fácil, pero tienes que hacerlo cada día,
// es la parte difícil, pero se vuelve más fácil.
// Crecer duele.
// La única manera de pasar esa barrera es pasandola.
// No sirve de nada hacer sacrificios si no tienes disciplina.
// Cae 7 veces, levántate 8.
// LA DISCIPLINA es el puente entre tus metas y tus logros.
// Las indisciplinadas son mi debilidad
// Take a sad song and make it better
