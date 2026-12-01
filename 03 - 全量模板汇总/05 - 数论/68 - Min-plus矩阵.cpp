struct MinMatrix {
    static constexpr int inf = 1LL << 60;
    int n;
    vector<vector<int>> a;
    MinMatrix(int n) : n(n), a(n + 1, vector<int>(n + 1, inf)) {}
    vector<int> &operator[](int i) { return a[i]; }
    const vector<int> &operator[](int i) const { return a[i]; }
    static MinMatrix unit(int n) {
        MinMatrix r(n);
        for (int i = 1; i <= n; i++) r[i][i] = 0;
        return r;
    }
    MinMatrix operator+(const MinMatrix &b) const {
        MinMatrix r(n);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) r[i][j] = min(a[i][j], b[i][j]);
        return r;
    }
    MinMatrix operator*(const MinMatrix &b) const {
        MinMatrix r(n);
        for (int i = 1; i <= n; i++)
            for (int k = 1; k <= n; k++) if (a[i][k] != inf)
                for (int j = 1; j <= n; j++) if (b[k][j] != inf)
                    r[i][j] = min(r[i][j], a[i][k] + b[k][j]);
        return r;
    }
    MinMatrix pow(int k) const {
        MinMatrix b = *this, r = unit(n);
        while (k) {
            if (k & 1) r = r * b;
            k >>= 1;
            if (k) b = b * b;
        }
        return r;
    }
};
