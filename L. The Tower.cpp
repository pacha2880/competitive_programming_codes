#include <bits/stdc++.h>
using namespace std;

static const int V = 1'000'000'000;

/*
    Estilo "segtree merging" (mzhang2021's cp-blog): arreglos planos
    en vez de una clase, "punteros" que son solo índices, y el nodo 0
    como nulo (cnt[0] = 0, lc[0] = rc[0] = fa[0] = 0).

    cnt[u]: cuántas hojas del intervalo de u pertenecen al conjunto
            representado por u.
    fa[u]:  padre de u. Como las raíces cambian con cada split/merge
            pero las hojas quedan fijas, fa[] es lo que nos deja
            encontrar la raíz vigente de una hoja (findRoot).
*/
vector<int> cnt, lc, rc, fa;

// leaf[i] = nodo de la i-ésima coordenada consultada (queries[i]).
// Se llena de una vez en buildPath, de paso mientras se construye
// el camino hasta esa hoja.
vector<int> leaf;

int newNode(int c) {
    cnt.push_back(c);
    lc.push_back(0);
    rc.push_back(0);
    fa.push_back(0);
    return (int)cnt.size() - 1;
}

// u representa su intervalo completo sin haberlo bajado todavía:
// lo expande un nivel, creando los dos hijos reales.
void expand(int u, int l, int r) {
    if (l == r || lc[u] || rc[u])
        return;

    int m = l + (r - l) / 2;
    lc[u] = newNode(m - l + 1);
    rc[u] = newNode(r - m);
    fa[lc[u]] = u;
    fa[rc[u]] = u;
}

// Construye el camino real hasta la hoja x para que su índice quede
// fijo para siempre, y de paso guarda leaf[idx] = esa hoja (idx es
// la posición de x dentro de queries).
void buildPath(int u, int l, int r, int x, int idx) {
    if (l == r) {
        leaf[idx] = u;
        return;
    }

    expand(u, l, r);
    int m = l + (r - l) / 2;

    if (x <= m)
        buildPath(lc[u], l, m, x, idx);
    else
        buildPath(rc[u], m + 1, r, x, idx);
}

// Separa las primeras k hojas (en orden) del conjunto de u en un
// árbol nuevo. Devuelve {raíz de esas k, raíz de lo que sobra}.
pair<int, int> split(int u, int l, int r, int k) {
    if (k == 0)
        return {0, u};
    if (k == cnt[u])
        return {u, 0};

    expand(u, l, r);
    int m = l + (r - l) / 2;
    int leftCnt = cnt[lc[u]];

    if (k <= leftCnt) {
        auto [a, b] = split(lc[u], l, m, k);

        int A = newNode(k);
        lc[A] = a;
        if (a) fa[a] = A;

        lc[u] = b;
        cnt[u] -= k;
        if (b) fa[b] = u;

        return {A, u};
    } else {
        auto [a, b] = split(rc[u], m + 1, r, k - leftCnt);

        int B = newNode(cnt[u] - k);
        rc[B] = b;
        if (b) fa[b] = B;

        rc[u] = a;
        cnt[u] = k;
        if (a) fa[a] = u;

        return {u, B};
    }
}

// Funde b dentro de a (b queda descartado). Como en el blog: si
// alguno está vacío devolvemos el otro, si no, fundimos ambos hijos.
int merge(int a, int b, int l, int r) {
    if (!a) return b;
    if (!b) return a;

    int m = l + (r - l) / 2;

    lc[a] = merge(lc[a], lc[b], l, m);
    if (lc[a]) fa[lc[a]] = a;

    rc[a] = merge(rc[a], rc[b], m + 1, r);
    if (rc[a]) fa[rc[a]] = a;

    cnt[a] += cnt[b];
    return a;
}

int findRoot(int u) {
    while (fa[u])
        u = fa[u];
    return u;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<pair<int, long long>> ev(n);
    vector<long long> queries;
    queries.reserve(n);

    int users = 0;

    for (auto &[type, x] : ev) {
        cin >> type >> x;

        if (type == 3)
            queries.push_back(x);
        if (type == 1)
            ++users;
    }

    // Coordenadas que realmente necesitamos poder consultar (todas
    // dentro de [1, V]).
    sort(queries.begin(), queries.end());
    queries.erase(unique(queries.begin(), queries.end()), queries.end());

    cnt.reserve(45'000'000);
    lc.reserve(45'000'000);
    rc.reserve(45'000'000);
    fa.reserve(45'000'000);
    newNode(0); // nodo nulo

    int emptyRoot = newNode(V);

    // Precconstruimos el camino hasta cada posición consultada, así
    // su nodo queda fijo sin importar los splits/merges que vengan.
    leaf.resize(queries.size());
    for (int i = 0; i < (int)queries.size(); ++i)
        buildPath(emptyRoot, 1, V, (int)queries[i], i);

    // owner[root]: usuario dueño de ese árbol (solo importa en raíces).
    vector<int> owner(cnt.size(), 0);
    vector<int> userRoot(users + 1, 0);
    int nextUser = 0;

    for (auto [type, x] : ev) {
        if (type == 1) {
            ++nextUser;

            // Solo representamos las líneas 1..V; el resto nunca
            // puede afectar ninguna consulta dentro de ese rango.
            int k = (int)min<long long>(x, cnt[emptyRoot]);
            if (k == 0) {
                userRoot[nextUser] = 0;
                continue;
            }

            auto [taken, remaining] = split(emptyRoot, 1, V, k);
            userRoot[nextUser] = taken;
            emptyRoot = remaining;

            if ((int)owner.size() < (int)cnt.size())
                owner.resize(cnt.size(), 0);
            owner[taken] = nextUser;

        } else if (type == 2) {
            int u = (int)x;
            if (userRoot[u] == 0)
                continue;

            // Las líneas de este usuario vuelven al conjunto vacío.
            emptyRoot = merge(emptyRoot, userRoot[u], 1, V);

            if ((int)owner.size() < (int)cnt.size())
                owner.resize(cnt.size(), 0);
            owner[emptyRoot] = 0;

            userRoot[u] = 0;

        } else {
            int id = lower_bound(queries.begin(), queries.end(), x) - queries.begin();
            int root = findRoot(leaf[id]);
            cout << owner[root] << '\n';
        }
    }

    return 0;
}
