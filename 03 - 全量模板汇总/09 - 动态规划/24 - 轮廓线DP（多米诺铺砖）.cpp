template <class T>
T domino(int n, int m) {
    if (n < m) swap(n, m);
    if (!m) return T(1);
    int z = 1LL << m;
    vector<T> f(z), g(z);
    f[0] = T(1);
    for (int r = 0; r < n; ++r) {
        for (int c = 0; c < m; ++c) {
            fill(g.begin(), g.end(), T{});
            for (int s = 0; s < z; ++s) {
                if (s & 1) g[s >> 1] += f[s];
                else {
                    if (r + 1 < n) g[(s >> 1) | (1LL << (m - 1))] += f[s];
                    if (c + 1 < m && !(s & 2)) g[(s >> 1) | 1] += f[s];
                }
            }
            f.swap(g);
        }
    }
    return f[0];
}
