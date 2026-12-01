struct KRT {
    struct Edge {
        int u, v, w;
    };
    int n, tot, lg;
    vector<int> val, siz, fa, dep, bel;
    vector<pii> son;
    vector<vector<int>> up;

    KRT(int n) : n(n) {}
    void build(vector<Edge> e) {
        tot = n;
        int cap = 2 * n + 1;
        vector<int> f(cap);
        iota(f.begin(), f.end(), 0LL);
        val.assign(cap, 0);
        siz.assign(cap, 0);
        fa.assign(cap, 0);
        dep.assign(cap, 0);
        son.assign(cap, {0, 0});
        bel.assign(n + 1, 0);
        for (int u = 1; u <= n; u++) siz[u] = 1;
        auto find = [&](int u) {
            while (f[u] != u) u = f[u] = f[f[u]];
            return u;
        };
        sort(e.begin(), e.end(), [](const Edge &a, const Edge &b) { return a.w < b.w; });
        for (auto [u, v, w] : e) {
            int x = find(u), y = find(v);
            if (x == y) continue;
            ++tot;
            val[tot] = w;
            siz[tot] = siz[x] + siz[y];
            son[tot] = {x, y};
            fa[x] = fa[y] = tot;
            f[x] = f[y] = tot;
        }
        for (int u = 1; u <= n; u++) bel[u] = find(u);

        lg = 1;
        while ((1LL << lg) <= tot) lg++;
        up.assign(tot + 1, vector<int>(lg));
        for (int u = tot; u >= 1; u--) { // 父节点编号总大于子节点
            dep[u] = dep[fa[u]] + 1;
            up[u][0] = fa[u];
            for (int k = 1; k < lg; k++) up[u][k] = up[up[u][k - 1]][k - 1];
        }
    }
    int lca(int u, int v) const {
        if (bel[u] != bel[v]) return 0;
        if (dep[u] < dep[v]) swap(u, v);
        int d = dep[u] - dep[v];
        for (int k = 0; k < lg; k++) {
            if (d >> k & 1) u = up[u][k];
        }
        if (u == v) return u;
        for (int k = lg - 1; k >= 0; k--) {
            if (up[u][k] != up[v][k]) u = up[u][k], v = up[v][k];
        }
        return fa[u];
    }
    optional<int> ask(int u, int v) const {
        int p = lca(u, v);
        if (!p) return nullopt;
        if (u == v) return 0;
        return val[p];
    }
    int count(int u, int w) const {
        for (int k = lg - 1; k >= 0; k--) {
            int p = up[u][k];
            if (p && val[p] <= w) u = p;
        }
        return siz[u];
    }
};
