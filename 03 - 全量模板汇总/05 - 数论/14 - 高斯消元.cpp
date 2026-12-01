int gauss(vector<vector<ld>> a, int m, vector<ld> &ans, ld eps = 1E-9) {
    int n = a.size(), r = 0;
    vector<int> pos;
    ans.clear();
    for (int c = 0; c < m && r < n; c++) {
        int p = r;
        for (int i = r + 1; i < n; i++)
            if (abs(a[i][c]) > abs(a[p][c])) p = i;
        if (abs(a[p][c]) <= eps) continue;
        swap(a[p], a[r]);
        ld v = a[r][c];
        for (int j = c; j <= m; j++) a[r][j] /= v;
        for (int i = 0; i < n; i++) {
            if (i == r || abs(a[i][c]) <= eps) continue;
            ld x = a[i][c];
            for (int j = c; j <= m; j++) a[i][j] -= x * a[r][j];
        }
        pos.push_back(c);
        r++;
    }
    for (int i = r; i < n; i++) {
        if (abs(a[i][m]) > eps) return -1;
    }
    ans.assign(m, 0);
    for (int i = 0; i < r; i++) ans[pos[i]] = a[i][m];
    return m - r;
}
