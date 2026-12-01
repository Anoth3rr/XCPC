struct GHTree {
    int n;
    Flow<int> flow;
    vector<vector<pii>> g;
    vector<vector<int>> ans;

    GHTree(int n) : n(n), flow(n) {}
    void add(int u, int v, int w) {
        flow.add(u, v, w);
        flow.add(v, u, w);
    }
    void build() {
        vector<int> fa(n + 1, 1), cut(n + 1);
        fa[1] = 0;
        for (int s = 2; s <= n; s++) {
            for (int i = 0; i < flow.ver.size(); i += 2) {
                flow.ver[i].w += flow.ver[i ^ 1].w;
                flow.ver[i ^ 1].w = 0;
            }
            int t = fa[s], w = flow.work(s, t);
            auto &d = flow.d; // 最后一轮失败 BFS：d[u] != -1 表示残量可达
            cut[s] = w;
            for (int u = s + 1; u <= n; u++) {
                if (fa[u] == t && d[u] != -1) fa[u] = s;
            }
            if (fa[t] && d[fa[t]] != -1) {
                fa[s] = fa[t], fa[t] = s;
                cut[s] = cut[t], cut[t] = w;
            }
        }

        g.assign(n + 1, {});
        for (int u = 2; u <= n; u++) {
            g[u].push_back({fa[u], cut[u]});
            g[fa[u]].push_back({u, cut[u]});
        }
        ans.assign(n + 1, vector<int>(n + 1));
        for (int s = 1; s <= n; s++) {
            auto dfs = [&](auto &&self, int u, int fa, int w) -> void {
                ans[s][u] = w;
                for (auto [v, c] : g[u]) {
                    if (v != fa) self(self, v, u, min(w, c));
                }
            };
            dfs(dfs, s, 0, flow.inf);
            ans[s][s] = 0;
        }
    }
    int ask(int u, int v) const { return ans[u][v]; }
};
