struct Steiner {
    static constexpr int inf = 1LL << 60;
    int n;
    vector<vector<pii>> g;
    Steiner(int n) : n(n), g(n + 1) {}
    void add(int u, int v, int w) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    int work(const vector<int> &t) const {
        int k = t.size(), s = 1LL << k;
        if (!k) return 0;
        vector f(s, vector<int>(n + 1, inf));
        for (int i = 0; i < k; i++) f[1LL << i][t[i]] = 0;
        for (int m = 1; m < s; m++) {
            for (int a = (m - 1) & m; a; a = (a - 1) & m) {
                int b = m ^ a;
                if (a >= b) continue;
                for (int u = 1; u <= n; u++) f[m][u] = min(f[m][u], f[a][u] + f[b][u]);
            }
            priority_queue<pii, vector<pii>, greater<pii>> pq;
            for (int u = 1; u <= n; u++) if (f[m][u] < inf) pq.push({f[m][u], u});
            while (pq.size()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != f[m][u]) continue;
                for (auto [v, w] : g[u]) if (d + w < f[m][v]) {
                    f[m][v] = d + w;
                    pq.push({f[m][v], v});
                }
            }
        }
        int r = *min_element(f.back().begin() + 1, f.back().end());
        return r == inf ? -1 : r;
    }
};
