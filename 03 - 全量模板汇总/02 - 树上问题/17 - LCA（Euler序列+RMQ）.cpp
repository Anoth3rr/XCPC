struct Tree {
    int n, tim;
    vector<vector<int>> g, st;
    vector<int> fa, dep, dfn, out, rev, pos;

    Tree(int n) : n(n), tim(0), g(n + 1), fa(n + 1), dep(n + 1), dfn(n + 1), out(n + 1), rev(n + 1), pos(n + 1) {}

    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    int get(int u, int v) const {
        return dep[u] < dep[v] ? u : v;
    }

    void work(int rt = 1) {
        tim = 0;
        fa[rt] = dep[rt] = 0;
        vector<int> ord(1), it(n + 1), stk{rt};
        while (stk.size()) {
            int u = stk.back();
            if (!it[u]) {
                dfn[u] = ++tim;
                rev[tim] = u;
                pos[u] = ord.size();
                ord.push_back(u);
            }
            if (it[u] == g[u].size()) {
                out[u] = tim;
                stk.pop_back();
                if (stk.size()) ord.push_back(stk.back());
            } else {
                int v = g[u][it[u]++];
                if (v == fa[u]) continue;
                fa[v] = u;
                dep[v] = dep[u] + 1;
                stk.push_back(v);
            }
        }
        int m = ord.size();
        m--;
        st.clear();
        st.push_back(move(ord));
        for (int k = 1; (1LL << k) <= m; k++) {
            int len = 1LL << k;
            st.emplace_back(m - len + 2);
            for (int i = 1; i + len - 1 <= m; i++) {
                st[k][i] = get(st[k - 1][i], st[k - 1][i + (len >> 1)]);
            }
        }
    }

    int lca(int u, int v) const {
        int l = pos[u], r = pos[v];
        if (l > r) swap(l, r);
        int k = __lg(r - l + 1);
        return get(st[k][l], st[k][r - (1LL << k) + 1]);
    }

    int dis(int u, int v) const {
        return dep[u] + dep[v] - 2 * dep[lca(u, v)];
    }

    bool anc(int u, int v) const {
        return dfn[u] <= dfn[v] && dfn[v] <= out[u];
    }
};
