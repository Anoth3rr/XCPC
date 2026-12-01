struct DomTree {
    int n;
    vector<vector<int>> g;
    DomTree(int n) : n(n), g(n + 1) {}
    void add(int u, int v) { g[u].push_back(v); }
    vector<int> work(int rt) const {
        vector<int> dfn(n + 1), rev(n + 1), fa(n + 1), it(n + 1), stk{rt};
        int tim = 1;
        dfn[rt] = 1;
        rev[1] = rt;
        while (stk.size()) {
            int u = stk.back();
            if (it[u] == g[u].size()) {
                stk.pop_back();
                continue;
            }
            int v = g[u][it[u]++];
            if (!dfn[v]) {
                dfn[v] = ++tim;
                rev[tim] = v;
                fa[tim] = dfn[u];
                stk.push_back(v);
            }
        }
        vector<vector<int>> rg(tim + 1), buc(tim + 1);
        for (int u = 1; u <= n; u++) if (dfn[u]) {
            for (int v : g[u]) rg[dfn[v]].push_back(dfn[u]);
        }
        vector<int> sem(tim + 1), lab(tim + 1), anc(tim + 1), dom(tim + 1);
        iota(sem.begin(), sem.end(), 0);
        lab = sem;
        auto eval = [&](int x) {
            stk.clear();
            for (int u = x; anc[u] && anc[anc[u]]; u = anc[u]) stk.push_back(u);
            while (stk.size()) {
                int u = stk.back(), v = anc[u];
                stk.pop_back();
                if (sem[lab[v]] < sem[lab[u]]) lab[u] = lab[v];
                anc[u] = anc[v];
            }
            return lab[x];
        };
        for (int u = tim; u >= 2; u--) {
            for (int v : rg[u]) sem[u] = min(sem[u], sem[eval(v)]);
            buc[sem[u]].push_back(u);
            anc[u] = fa[u];
            for (int v : buc[fa[u]]) {
                int x = eval(v);
                dom[v] = sem[x] < sem[v] ? x : fa[u];
            }
            buc[fa[u]].clear();
        }
        vector<int> r(n + 1);
        for (int u = 2; u <= tim; u++) {
            if (dom[u] != sem[u]) dom[u] = dom[dom[u]];
            r[rev[u]] = rev[dom[u]];
        }
        return r;
    }
};
