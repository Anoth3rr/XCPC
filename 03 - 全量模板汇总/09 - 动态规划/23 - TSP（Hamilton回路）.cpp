constexpr int inf = 1LL << 60;
int tsp(const vector<vector<int>> &w, int s = 1) {
    int n = w.size();
    n--;
    if (n == 1) return 0;
    int z = 1LL << n;
    vector f(z, vector<int>(n, inf));
    f[1LL << (s - 1)][s - 1] = 0;
    for (int m = 0; m < z; m++) {
        for (int u = 0; u < n; u++) if (f[m][u] != inf) {
            for (int v = 0; v < n; v++) if (!(m >> v & 1) && w[u + 1][v + 1] != inf) {
                int t = m | (1LL << v);
                f[t][v] = min(f[t][v], f[m][u] + w[u + 1][v + 1]);
            }
        }
    }
    int r = inf;
    for (int u = 1; u <= n; u++) {
        if (f[z - 1][u - 1] != inf && w[u][s] != inf) r = min(r, f[z - 1][u - 1] + w[u][s]);
    }
    return r;
}
