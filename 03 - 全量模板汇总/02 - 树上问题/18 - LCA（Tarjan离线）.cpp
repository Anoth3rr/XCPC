struct Tree {
    int n;
    vector<vector<int>> g;
    vector<vector<pii>> q;
    vector<int> ans;
    Tree(int n) : n(n), g(n + 1), q(n + 1) {}
    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int ask(int u, int v) {
        int id = ans.size();
        ans.push_back(0);
        q[u].push_back({v, id});
        q[v].push_back({u, id});
        return id;
    }
    vector<int> work(int rt = 1) {
        vector<int> f(n + 1), siz(n + 1, 1), anc(n + 1);
        vector<int> fa(n + 1), it(n + 1), st{rt};
        vector<bool> vis(n + 1);
        iota(f.begin(), f.end(), 0);
        anc = f;
        auto find = [&](int u) {
            while (u != f[u]) u = f[u] = f[f[u]];
            return u;
        };
        while (st.size()) {
            int u = st.back();
            if (it[u] < g[u].size()) {
                int v = g[u][it[u]++];
                if (v == fa[u]) continue;
                fa[v] = u;
                st.push_back(v);
            } else {
                vis[u] = true;
                for (auto [v, id] : q[u]) if (vis[v]) ans[id] = anc[find(v)];
                st.pop_back();
                if (fa[u]) {
                    int x = find(u), y = find(fa[u]);
                    if (siz[x] < siz[y]) swap(x, y);
                    f[y] = x;
                    siz[x] += siz[y];
                    anc[x] = fa[u];
                }
            }
        }
        return ans;
    }
};
