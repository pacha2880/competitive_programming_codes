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
const int tam = 300010;
const int MOD = 1000000007;
const int MOD1 = 998244353;
const double DINF=1e100;
const double EPS = 1e-9;
const double PI = acos(-1);

int t[4 * tam], l[4 * tam];
void init(int b, int e, int node)
{
    t[node] = l[node] = 0;
    if(b == e)
        return;
    index;
    init(b, mid, l);
    init(mid + 1, e, r);
}
void push(int b, int e, int node)
{
    if(l[node])
    {
        t[node] += l[node];
        if(b < e)
            l[node * 2 + 1] += l[node], l[node * 2 + 2] += l[node];
        l[node] = 0;
    }
}
int query(int b, int e, int node, int pos)
{
    push(b, e, node);
    if(b == e)
        return t[node];
    index;
    if(mid >= pos)
        return query(b, mid, l, pos);
    return query(mid + 1, e, r, pos);
}
void update(int b, int e, int node, int i, int j, int val)
{
    if(b > e) return;
    push(b, e, node);
    if(e < i || b > j)
        return;
    if(b >= i && e <= j)
    {
        l[node] += val;
        push(b, e, node);
        return;
    }
    index;
    update(b, mid, l, i, j, val);
    update(mid + 1, e, r, i, j, val);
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
        string s;
        cin>>s;
        vii estado(5, {n, 0});
        vi res(n);
        fore(i, 0, n){
            res[i] = (i + 1) * (n - i);
        }
        init(0, n - 1, 0);
        fore(i, 0, n){
            char ch = s[i];
            if(ch == '2'){
                estado[3] = {min(estado[3].f, estado[2].f), max(estado[3].s, estado[2].s)};
                estado[2] = {n, 0};
                estado[1] = {min({estado[1].f, i, estado[0].f}), i};
                estado[0] = {n, 0};
                // estado[3] += estado[2];
                // estado[2] = 0;
                // estado[1] += estado[0];
                // estado[0] = 0;
            }
            else if(ch == '0'){
                estado[2] = {min(estado[2].f, estado[1].f), max(estado[2].s, estado[1].s)};
                estado[1] = {n, 0};
                estado[0] = {min(estado[0].f, i), i};
                // estado[2] += estado[1];
                // estado[1] = 0;
                // estado[0]++;
            }
            else if(ch == '5'){
                estado[4] = {min(estado[4].f, estado[3].f), max(estado[4].s, estado[3].s)};
                estado[3] = {n, 0};
                estado[0] = {min(estado[0].f, i), i};
                // estado[4] += estado[3];
                // estado[3] = 0;
                // estado[0]++;
            }
            else if(ch == '6'){
                estado[4] = {n, 0};
                estado[3] = {n, 0};
                estado[0] = {min(estado[0].f, i), i};
                // estado[4] = 0;
                // estado[3] = 0;
                // estado[0]++;
            }
            else
                estado[0].f = min(estado[0].f, i);
            if(estado[4].f <= estado[4].s){
                update(0, n - 1, 0, estado[4].f, estado[4].s, 1);
                if(i < n - 1)
                    update(0, n - 1, 0, i + 1, i + 1, -(estado[4].s - estado[4].f + 1));
            }
            // cout<<i<<'\n';
            // fore(i, 1, 5)
            //     cout<<estado[i].f<<' '<<estado[i].s<<'\n';

        }
        int can = 0;
        fore(i, 0, n){
            can += query(0, n - 1, 0, i);
            cout<<res[i] - can<<' ';
        }
        cout<<'\n';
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
