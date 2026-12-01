template<class F>
auto knuth(int n, F cost) {
    vector<vector<int>> f(n + 1, vector<int>(n + 1));
    auto p = f;
    for (int i = 1; i <= n; i++) p[i][i] = i;
    for (int d = 2; d <= n; d++) {
        for (int l = 1, r = d; r <= n; l++, r++) {
            int a = p[l][r - 1], b = min(r - 1, p[l + 1][r]);
            p[l][r] = a;
            f[l][r] = f[l][a] + f[a + 1][r];
            for (int k = a + 1; k <= b; k++) {
                int v = f[l][k] + f[k + 1][r];
                if (v < f[l][r]) {
                    f[l][r] = v;
                    p[l][r] = k;
                }
            }
            f[l][r] += cost(l, r);
        }
    }
    return pair{move(f), move(p)};
}
