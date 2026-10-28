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
const double PI = acos(-1);
int t[4 * tam], laz[4 * tam];
void push(int node, int b, int e){
	if(laz[node]){
		t[node] += (e - b + 1) * laz[node];
		if(b < e){
			laz[node * 2 + 1] += laz[node];
			laz[node * 2 + 2] += laz[node];
		}
		laz[node] = 0;
	}
}
void update(int node, int b, int e, int i, int j, int val){
	if(b > e) return;
	push(node, b, e);
	if(e < i || b > j) return;
	if(b >= i && e <= j){
		laz[node] += val;
		push(node, b, e);
		return;
	}
	index;
	update(l, b, mid, i, j, val);
	update(r, mid + 1, e, i, j, val);
	t[node] = t[l] + t[r];
}
int query(int node, int b, int e, int i, int j){
	push(node, b, e);
	if(b >= i && e <= j)
		return t[node];
	index;
	if(j <= mid)
		return query(l, b, mid, i, j);
	if(i > mid)
		return query(r, mid + 1, e, i, j);
	return query(l, b, mid, i, j) + query(r, mid + 1, e, i, j);
}
signed main()
{
	ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	// freopen("asd.txt", "r", stdin);
	// freopen("qwe.txt", "w", stdout); 
	int n, q;
	cin>>n>>q;
	vi ar(n);
	fore(i, 0, n) cin>>ar[i];
	mat que(q);
	fore(i, 0, q){
		int a, b;
		cin>>a>>b;
		que[i] = {a - 1, b - 1, i};
	}
	sort(all(que));
	int nexo = n - 1;
	stack<int> st;
	ar.pb(MOD);
	st.push(n);
	vi res(q);
	forev(i, q - 1, -1){
		while(nexo >= que[i][0])
		{
			while(ar[st.top()] < ar[nexo]){
				int popo = st.top();
				st.pop();
				// cout<<nexo<<' '<<popo<<' '<<ar[nexo]<<' '<<ar[popo]<<'\n';
				update(0, 0, n - 1, popo, st.top() - 1, ar[nexo] - ar[popo]);
			}
			st.push(nexo);
			nexo--;
		}
		res[que[i][2]] = query(0, 0, n - 1, que[i][0], que[i][1]);
	}
	fore(i, 0, q)
		cout<<res[i]<<'\n';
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
