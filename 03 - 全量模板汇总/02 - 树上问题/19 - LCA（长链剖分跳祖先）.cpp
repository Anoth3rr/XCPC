struct Tree {
    int n, lg;
    vector<vector<int>> g, val, up, dn;
    vector<int> dep, fa, son, len, top;
    Tree(int n) : n(n), lg(__lg(n) + 1), g(n + 1), val(n + 1, vector<int>(lg)),
        dep(n + 1), fa(n + 1), son(n + 1), len(n + 1), top(n + 1) {}
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    void work(int rt = 1) {
        fill(son.begin(), son.end(), 0);
        fill(len.begin(), len.end(), 0);
        fa[rt] = dep[rt] = 0;
        vector<int> ord{rt};
        for (int i = 0; i < ord.size(); i++) {
            int u = ord[i];
            val[u][0] = fa[u];
            for (int k = 1; k < lg; k++) val[u][k] = val[val[u][k - 1]][k - 1];
            for (int v : g[u]) if (v != fa[u]) {
                fa[v] = u;
                dep[v] = dep[u] + 1;
                ord.push_back(v);
            }
        }
        for (int i = n - 1; i >= 0; i--) {
            int u = ord[i];
            for (int v : g[u]) if (v != fa[u] && len[v] > len[son[u]]) son[u] = v;
            len[u] = len[son[u]] + 1;
        }
        up.assign(n + 1, {});
        dn.assign(n + 1, {});
        for (int u : ord) if (!fa[u] || son[fa[u]] != u) {
            for (int v = u, i = 0; i < len[u]; i++, v = fa[v]) up[u].push_back(v);
            for (int v = u; v; v = son[v]) {
                top[v] = u;
                dn[u].push_back(v);
            }
        }
    }
    int jmp(int u, int k) const {
        if (k < 0 || k > dep[u]) return 0;
        if (!k) return u;
        int b = __lg(k);
        u = val[u][b];
        k -= 1LL << b;
        int t = top[u], d = dep[u] - dep[t];
        return k <= d ? dn[t][d - k] : up[t][k - d];
    }
    int lca(int u, int v) const {
        if (dep[u] < dep[v]) swap(u, v);
        u = jmp(u, dep[u] - dep[v]);
        if (u == v) return u;
        for (int k = lg - 1; k >= 0; k--) if (val[u][k] != val[v][k]) {
            u = val[u][k];
            v = val[v][k];
        }
        return fa[u];
    }
    int dis(int u, int v) const {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }
};
