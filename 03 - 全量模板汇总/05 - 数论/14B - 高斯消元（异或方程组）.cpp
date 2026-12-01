template<int M> int xorGauss(vector<bitset<M>> a, int m, vector<int> &ans) {
    int n = a.size(), r = 0;
    vector<int> pos;
    ans.clear();
    for (int c = 0; c < m && r < n; c++) {
        int p = r;
        while (p < n && !a[p][c]) p++;
        if (p == n) continue;
        swap(a[p], a[r]);
        for (int i = 0; i < n; i++) {
            if (i != r && a[i][c]) a[i] ^= a[r];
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
