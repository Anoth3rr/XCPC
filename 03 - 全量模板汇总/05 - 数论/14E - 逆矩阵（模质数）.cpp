bool inv(vector<vector<int>> a, int mod, vector<vector<int>> &b) {
    int n = a.size();
    b.assign(n, vector<int>(n));
    for (int i = 0; i < n; i++) {
        b[i][i] = 1;
        for (int &x : a[i]) {
            x %= mod;
            if (x < 0) x += mod;
        }
    }
    for (int c = 0; c < n; c++) {
        int p = c;
        while (p < n && !a[p][c]) p++;
        if (p == n) {
            b.clear();
            return false;
        }
        swap(a[p], a[c]);
        swap(b[p], b[c]);
        int v = power(a[c][c], mod - 2, mod);
        for (int j = 0; j < n; j++) {
            a[c][j] = mul(a[c][j], v, mod);
            b[c][j] = mul(b[c][j], v, mod);
        }
        for (int i = 0; i < n; i++) {
            int x = a[i][c];
            if (i == c || !x) continue;
            for (int j = 0; j < n; j++) {
                a[i][j] -= mul(x, a[c][j], mod);
                b[i][j] -= mul(x, b[c][j], mod);
                if (a[i][j] < 0) a[i][j] += mod;
                if (b[i][j] < 0) b[i][j] += mod;
            }
        }
    }
    return true;
}
