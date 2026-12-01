struct CenTree {
    static constexpr int inf = 1LL << 60;
    int n;
    vector<vector<pii>> g, p;
    vector<int> fa; // 点分树上的父节点
    vector<bool> on;
    vector<multiset<int>> q;

    CenTree(int n) : n(n), g(n + 1), p(n + 1), fa(n + 1), on(n + 1), q(n + 1) {}
    void add(int u, int v, int w = 1) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    void clear() {
        fill(on.begin(), on.end(), false);
        for (auto &s : q) s.clear();
    }
    void build(int rt = 1) {
        clear();
        fill(fa.begin(), fa.end(), 0);
        for (auto &v : p) v.clear();
        vector<int> siz(n + 1), pre(n + 1), ord;
        vector<bool> ban(n + 1);
        vector<array<int, 3>> st;
        auto dfs = [&](auto &&self, int rt, int f) -> void {
            ord = {rt};
            pre[rt] = 0;
            for (int i = 0; i < ord.size(); i++) {
                int u = ord[i];
                for (auto [v, w] : g[u]) {
                    if (v == pre[u] || ban[v]) continue;
                    pre[v] = u;
                    ord.push_back(v);
                }
            }
            int tot = ord.size(), c = rt;
            for (int i = tot - 1; i >= 0; i--) {
                int u = ord[i], mx = 0;
                siz[u] = 1;
                for (auto [v, w] : g[u]) {
                    if (v == pre[u] || ban[v]) continue;
                    siz[u] += siz[v];
                    mx = max(mx, siz[v]);
                }
                if (max(mx, tot - siz[u]) <= tot / 2) c = u;
            }
            fa[c] = f;
            ban[c] = true;
            st = {{c, 0, 0}};
            while (st.size()) {
                auto [u, pr, d] = st.back();
                st.pop_back();
                p[u].push_back({c, d});
                for (auto [v, w] : g[u]) {
                    if (v != pr && !ban[v]) st.push_back({v, u, d + w});
                }
            }
            for (auto [v, w] : g[c]) {
                if (!ban[v]) self(self, v, c);
            }
        };
        if (n) dfs(dfs, rt, 0);
    }
    bool set(int u, bool v) {
        if (on[u] == v) return false;
        on[u] = v;
        for (auto [c, d] : p[u]) {
            if (v) q[c].insert(d);
            else q[c].erase(q[c].find(d));
        }
        return true;
    }
    bool add(int u) {
        return set(u, true);
    }
    bool del(int u) {
        return set(u, false);
    }
    int ask(int u) const {
        int ans = inf;
        for (auto [c, d] : p[u]) {
            if (q[c].size()) ans = min(ans, d + *q[c].begin());
        }
        return ans == inf ? -1 : ans;
    }
};
