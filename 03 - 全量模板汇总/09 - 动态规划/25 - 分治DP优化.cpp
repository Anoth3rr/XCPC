constexpr int inf = 4E18;
template<class F>
void divide(const vector<int> &f, vector<int> &g, vector<int> &p,
            F cost) {
    int n = f.size() - 1;
    g.assign(n + 1, inf);
    p.assign(n + 1, -1);
    auto dfs = [&](auto &&self, int l, int r, int ql, int qr) -> void {
        if (l > r) return;
        int m = (l + r) / 2;
        for (int k = ql; k <= min(qr, m - 1); k++) {
            if (f[k] == inf) continue;
            int v = f[k] + cost(k + 1, m);
            if (v < g[m]) {
                g[m] = v;
                p[m] = k;
            }
        }
        int q = p[m] == -1 ? ql : p[m];
        self(self, l, m - 1, ql, q);
        self(self, m + 1, r, q, qr);
    };
    dfs(dfs, 1, n, 0, n - 1);
}
