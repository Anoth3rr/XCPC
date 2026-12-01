vector<Z> subConv(const vector<Z> &a, const vector<Z> &b) {
    int n = a.size();
    assert(n && n == b.size() && !(n & (n - 1)));
    int k = __builtin_ctzll(n);
    vector<vector<Z>> x(k + 1, vector<Z>(n)), y = x;
    for (int s = 0; s < n; s++) {
        int d = __builtin_popcountll(s);
        x[d][s] = a[s], y[d][s] = b[s];
    }
    for (auto &v : x) FWT::fwt(v, '|');
    for (auto &v : y) FWT::fwt(v, '|');
    vector<Z> r(n);
    for (int d = 0; d <= k; d++) {
        vector<Z> c(n);
        for (int i = 0; i <= d; i++) {
            for (int s = 0; s < n; s++) c[s] += x[i][s] * y[d - i][s];
        }
        FWT::fwt(c, '|', true);
        for (int s = 0; s < n; s++) {
            if (__builtin_popcountll(s) == d) r[s] = c[s];
        }
    }
    return r;
}
