int det(vector<vector<int>> a, int mod) {
    int n = a.size(), ans = 1;
    for (auto &v : a) {
        for (int &x : v) {
            x %= mod;
            if (x < 0) x += mod;
        }
    }
    for (int c = 0; c < n; c++) {
        int p = c;
        while (p < n && !a[p][c]) p++;
        if (p == n) return 0;
        if (p != c) {
            swap(a[p], a[c]);
            ans = mod - ans;
        }
        ans = mul(ans, a[c][c], mod);
        int iv = power(a[c][c], mod - 2, mod);
        for (int i = c + 1; i < n; i++) {
            if (!a[i][c]) continue;
            int x = mul(a[i][c], iv, mod);
            for (int j = c; j < n; j++) {
                a[i][j] -= mul(x, a[c][j], mod);
                if (a[i][j] < 0) a[i][j] += mod;
            }
        }
    }
    return ans;
}
