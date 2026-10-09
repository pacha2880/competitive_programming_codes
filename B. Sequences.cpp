#include <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
// #include <ext/rope>
#define int ll
#define mp              make_pair
#define pb              push_back
#define all(a)          (a).begin(), (a).end()
#define sz(a)           (int)a.size()
#define eq(a, b)        (fabs(a - b) < EPS)
#define md(a, b)        ((a) % b + b) % b
#define mod(a)          md(a, MOD)
#define _max(a, b)      ((a) > (b) ? (a) : (b))
#define srt(a)          sort(all(a))
#define mem(a, h)       memset(a, (h), sizeof(a))
#define f               first
#define s               second
#define forn(i, n)      for(int i = 0; i < n; i++)
#define fore(i, b, e)   for(int i = b; i < e; i++)
#define forev(i, b, e)  for(int i = b; i > e; i--)
#define forg(i, b, e, m) for(int i = b; i < e; i+=m)
#define index           int mid = (b + e) / 2, l = node * 2 + 1, r = l + 1;
#define DBG(x)          cerr<<#x<<" = "<<(x)<<endl
#define RAYA            cout<<"=============================="<<'\n'

using namespace std;

typedef long long ll;
typedef long double ld;
typedef unsigned long long ull;
typedef pair<int, int> ii;
typedef pair<pair<int, int>, int> iii;
typedef vector<int> vi;
typedef vector<ii> vii;
typedef vector<ll> vll;
typedef vector<vector<int>> mat;

const int tam = 200010;
const int MOD = 1000000007;
const int MOD1 = 998244353;
const double DINF=1e100;
const double EPS = 1e-9;
const double PI = acos(-1);

int pot(int b, int e){
    int res = 1;
    while(e){
        if(e & 1) res = res * b % MOD;
        b = b * b % MOD;
        e /= 2;
    }
    return res;
}

signed main()
{
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    int n;
    cin>>n;

    vi l(n);
    vi r(n);

    fore(i, 0, n)
        cin>>l[i]>>r[i];

    // Tighten L de izquierda a derecha
    fore(i, 1, n)
        l[i] = max(l[i], l[i - 1] + 1);

    // Tighten R de derecha a izquierda
    forev(i, n - 2, -1)
        r[i] = min(r[i], r[i + 1] - 1);

    fore(i, 0, n){
        if(l[i] > r[i]){
            cout<<0<<'\n';
            return 0;
        }
    }

    set<int> st;
    fore(i, 0, n)
        st.insert(l[i]), st.insert(r[i] + 1);

    vi puntos(all(st));
    int m = sz(puntos);

    // pref[j] = formas de construir j elementos usando SOLO segmentos anteriores
    vi pref(n + 1);
    pref[0] = 1;

    fore(i, 1, m){
        int lef = puntos[i - 1];
        int rig = puntos[i];
        int largo = rig - lef;

        vi C(n + 1);
        C[0] = 1;

        fore(k, 1, min(n, largo) + 1){
            C[k] = C[k - 1] * (largo - k + 1) % MOD * pot(k, MOD - 2) % MOD;
        }

        int can = 0;

        vi add(n + 1);

        fore(j, 0, n){
            if(l[j] <= lef && r[j] + 1 >= rig) {
                can++;

                fore(k, 1, min(can, largo) + 1){
                    add[j + 1] = (add[j + 1] + pref[j + 1 - k] * C[k]) % MOD;
                }
            }
        }

        fore(j, 1, n + 1)
            pref[j] = (pref[j] + add[j]) % MOD;
    }

    cout<<pref[n]<<'\n';

    return 0;
}