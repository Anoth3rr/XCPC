int kirch(int n, const vector<array<int, 3>> &e, int mod) {
    vector<vector<int>> a(n - 1, vector<int>(n - 1));
    auto add = [&](int u, int v, int w) {
        if (u == n || v == n) return;
        int &x = a[u - 1][v - 1];
        x = (i128(x) + w + mod) % mod;
    };
    for (auto [u, v, w] : e) {
        if (u == v) continue;
        w %= mod;
        if (w < 0) w += mod;
        add(u, u, w);
        add(v, v, w);
        add(u, v, -w);
        add(v, u, -w);
    }
    return det(move(a), mod);
}
