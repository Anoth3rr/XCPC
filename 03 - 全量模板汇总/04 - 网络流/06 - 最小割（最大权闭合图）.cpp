struct Closure {
    int n;
    vector<int> w, ans;
    vector<pii> e;
    Closure(int n) : n(n), w(n + 1) {}
    void add(int u, int v) { e.push_back({u, v}); }
    int work() {
        int s = n + 1, t = n + 2, sum = 0;
        Flow<int> f(t);
        for (int u = 1; u <= n; u++) {
            if (w[u] > 0) f.add(s, u, w[u]), sum += w[u];
            if (w[u] < 0) f.add(u, t, -w[u]);
        }
        for (auto [u, v] : e) f.add(u, v, sum + 1);
        int r = sum - f.work(s, t);
        f.bfs(s, t);
        ans.clear();
        for (int u = 1; u <= n; u++) if (f.d[u] != -1) ans.push_back(u);
        return r;
    }
};
