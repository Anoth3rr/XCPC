int modGauss(vector<vector<int>> a, int m, int mod, vector<int> &ans) {
    int n = a.size(), r = 0;
    vector<int> pos;
    ans.clear();
    for (auto &v : a) {
        for (int &x : v) {
            x %= mod;
            if (x < 0) x += mod;
        }
    }
    for (int c = 0; c < m && r < n; c++) {
        int p = r;
        while (p < n && !a[p][c]) p++;
        if (p == n) continue;
        swap(a[p], a[r]);
        int iv = power(a[r][c], mod - 2, mod);
        for (int j = c; j <= m; j++) a[r][j] = mul(a[r][j], iv, mod);
        for (int i = 0; i < n; i++) {
            int z = a[i][c];
            if (i == r || !z) continue;
            for (int j = c; j <= m; j++) {
                a[i][j] -= mul(z, a[r][j], mod);
                if (a[i][j] < 0) a[i][j] += mod;
            }
        }
        pos.push_back(c);
        r++;
    }
    for (int i = r; i < n; i++) {
        if (a[i][m]) return -1;
    }
    ans.assign(m, 0);
    for (int i = 0; i < r; i++) ans[pos[i]] = a[i][m];
    return m - r;
}
