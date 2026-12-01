struct Johnson {
    static constexpr int inf = 1LL << 60;
    int n;
    vector<array<int, 3>> e;
    vector<vector<int>> dis;

    Johnson(int n) : n(n) {}
    void add(int u, int v, int w) {
        e.push_back({u, v, w});
    }
    bool solve() {
        dis.clear();
        vector<int> h(n + 1); // 等价于从超级源点向所有点连零权边
        for (int k = 1; k <= n; k++) {
            auto pre = h;
            bool ok = false;
            for (auto [u, v, w] : e) {
                if (h[v] > pre[u] + w) {
                    h[v] = pre[u] + w;
                    ok = true;
                }
            }
            if (!ok) break;
            if (k == n) return false;
        }
        vector<vector<pii>> g(n + 1);
        for (auto [u, v, w] : e) g[u].push_back({v, w + h[u] - h[v]});

        dis.assign(n + 1, vector<int>(n + 1, inf));
        for (int s = 1; s <= n; s++) {
            auto &d = dis[s];
            priority_queue<pii, vector<pii>, greater<pii>> q;
            d[s] = 0;
            q.push({0, s});
            while (!q.empty()) {
                auto [du, u] = q.top();
                q.pop();
                if (du != d[u]) continue;
                for (auto [v, w] : g[u]) {
                    if (d[v] > du + w) {
                        d[v] = du + w;
                        q.push({d[v], v});
                    }
                }
            }
            for (int v = 1; v <= n; v++) {
                if (d[v] != inf) d[v] += h[v] - h[s];
            }
        }
        return true;
    }
};
