template<class F> Z burn(int n, F f) {
    Z r = 0;
    for (int i = 0; i < n; i++) r += f(i);
    return r / Z(n);
}
Z polya(Z c, const vector<vector<int>> &g) {
    return burn(g.size(), [&](int k) {
        const auto &p = g[k];
        vector<bool> vis(p.size());
        int cnt = 0;
        for (int u = 1; u < p.size(); u++) if (!vis[u]) {
            cnt++;
            for (int v = u; !vis[v]; v = p[v]) vis[v] = true;
        }
        return power(c, cnt);
    });
}
