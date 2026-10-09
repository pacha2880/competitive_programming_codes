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
	ll x, y, id, pri, val;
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
bool cmp(point a, point b){
    const point origin{0, 0};
    bool ba = a < origin, bb = b < origin;
    if (ba != bb) { return ba < bb; }
    return (a^b) > 0;
}
signed main()
{
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	// freopen("asd.txt", "r", stdin);
	// freopen("qwe.txt", "w", stdout); 
	int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<point> pupi;
        vi bala(n);
        fore(i, 0, n){
            point a, b;
            cin>>a.x>>a.y>>b.x>>b.y;
            int c;
            cin>>c;
            bala[i] = c;
            if(cmp(b, a))
                swap(a, b);
            a.id = b.id = i;
            a.val = b.val = c;
            a.pri = 1, b.pri = 0;
            pupi.pb(a);
            pupi.pb(b);
        }
        sort(all(pupi), cmp);
        fore(i, 0, 6 * n)
            pupi.pb(pupi[i]);
        vi muerto(n), inicio(n), gut(n);
        mat dentro(2, vi(n)), fuera(2, vi(n));
        int todos = n;
        int muertos = 0;
        int indice = 0;
        int susu = 0;
        int res = -1;
        fore(i, 0, 6 * n) {
            point rayo = pupi[i];
            point laser = {-rayo.y, rayo.x};
            // cout<<rayo.x<<' '<<rayo.y<<'\n';
            set<int> implicados;
            // fore(i, 0, n){
            //     cout<<i<<'\n';
            //     fore(j, 0, 2)
            //         cout<<dentro[j][i]<<' '<<fuera[j][i]<<'\n';
            // }
            while(indice < 8 * n && indice - i < n && (rayo ^ pupi[indice]) >= 0 && (pupi[indice] ^ laser) >= 0){
                auto cad = pupi[indice];
                if(!inicio[cad.id] && cad.pri == 1){
                    todos--;
                    inicio[cad.id] = 1;
                }
                // cout<<inicio[cad.id]<<' '<<cad.pri<<' '<<cad.id<<'\n';
                if(inicio[cad.id])
                    dentro[cad.pri][cad.id]++;
                implicados.insert(cad.id);
                indice++;
            }
            while(i < 8 * n && (rayo ^ pupi[i]) == 0){
                auto cad = pupi[i];
                if(inicio[cad.id])
                    fuera[cad.pri][cad.id]++;
                implicados.insert(cad.id);
                i++;
            }
            // cout<<todos<<'\n'<<'#'<<'\n';
            // for(int x : implicados)
            //     cout<<x<<": "<<dentro[1][x]<<' '<<fuera[1][x]<<' '<<dentro[0][x]<<' '<<fuera[0][x]<<'\n';
            // cout<<'\n';
            i--;
            if(todos == 0){
                for(int id : implicados){
                    if(dentro[1][id] > fuera[1][id] && dentro[0][id] == fuera[0][id] ||
                        dentro[1][id] == fuera[1][id] && dentro[0][id] > fuera[0][id]){
                        if(!gut[id]){
                            gut[id] = 1;
                            susu += bala[id];
                        }
                    }
                    else if(gut[id]){
                        gut[id] = 0;
                        susu -= bala[id];
                    }
                    if(dentro[1][id] == fuera[1][id] && dentro[0][id] == fuera[0][id]
                        && dentro[1][id] > dentro[0][id]){
                        if(!muerto[id]){
                            muerto[id] = 1;
                            muertos++;
                        }
                    }
                    else if(muerto[id]){
                        muerto[id] = 0;
                        muertos--;
                    }

                }
                // cout<<'#'<<muertos<<'\n';
                if(muertos == 0)
                    res = max(res, susu);
            }
        }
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
