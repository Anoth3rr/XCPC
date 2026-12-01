struct LP {
    struct Res { int type; ld val; vector<ld> x; };
    static constexpr ld eps = 1e-12L;
    int n, m;
    vector<int> bas, nb;
    vector<vector<ld>> a;

    LP(const vector<vector<ld>>& A, const vector<ld>& b,
                             const vector<ld>& c)
        : n(b.size()), m(c.size()), bas(n),
          nb(m + 1), a(n + 2, vector<ld>(m + 2, 0)) {
        assert(A.size() == n);
        for (int i = 0; i < n; ++i) {
            assert(A[i].size() == m);
            for (int j = 0; j < m; ++j) a[i][j] = A[i][j];
        }
        for (int i = 0; i < n; ++i) {
            bas[i] = m + i;
            a[i][m] = -1;
            a[i][m + 1] = b[i];
        }
        for (int j = 0; j < m; ++j) {
            nb[j] = j;
            a[n][j] = -c[j];
        }
        nb[m] = -1;
        a[n + 1][m] = 1;
    }

    void pivot(int row, int c) {
        ld inv = 1 / a[row][c];
        for (int i = 0; i < n + 2; ++i) {
            if (i == row) continue;
            for (int j = 0; j < m + 2; ++j) {
                if (j == c) continue;
                a[i][j] -= a[row][j] * a[i][c] * inv;
            }
        }
        for (int j = 0; j < m + 2; ++j) if (j != c) a[row][j] *= inv;
        for (int i = 0; i < n + 2; ++i) if (i != row) a[i][c] *= -inv;
        a[row][c] = inv;
        swap(bas[row], nb[c]);
    }

    bool simplex(int ph) {
        int obj = ph == 1 ? n + 1 : n;
        while (true) {
            int in = -1;
            for (int c = 0; c <= m; c++) {
                if ((ph == 2 && nb[c] == -1) || a[obj][c] >= -eps) continue;
                if (in == -1 || nb[c] < nb[in]) in = c;
            }
            if (in == -1) return true;

            int out = -1;
            for (int row = 0; row < n; ++row) {
                if (a[row][in] <= eps) continue;
                if (out == -1 ||
                    a[row][m + 1] / a[row][in] <
                        a[out][m + 1] / a[out][in] - eps ||
                    (fabsl(a[row][m + 1] / a[row][in] -
                           a[out][m + 1] / a[out][in]) <= eps &&
                     bas[row] < bas[out])) {
                    out = row;
                }
            }
            if (out == -1) return false;
            pivot(out, in);
        }
    }

    Res work() {
        if (n == 0) {
            for (int j = 0; j < m; ++j)
                if (a[n][j] < -eps) return {2, 0, {}};
            return {1, 0, vector<ld>(m, 0)};
        }

        int row = 0;
        for (int i = 1; i < n; ++i)
            if (a[i][m + 1] < a[row][m + 1]) row = i;
        if (a[row][m + 1] < -eps) {
            pivot(row, m);
            if (!simplex(1) || a[n + 1][m + 1] < -eps) {
                return {0, 0, {}};
            }
            if (fabsl(a[n + 1][m + 1]) > eps) {
                return {0, 0, {}};
            }
            for (int i = 0; i < n; ++i) {
                if (bas[i] != -1) continue;
                int c = -1;
                for (int j = 0; j <= m; j++)
                    if (fabsl(a[i][j]) > eps && (c == -1 || nb[j] < nb[c])) c = j;
                if (c != -1) pivot(i, c);
            }
        }
        if (!simplex(2)) return {2, 0, {}};
        vector<ld> sol(m, 0);
        for (int i = 0; i < n; ++i) {
            if (0 <= bas[i] && bas[i] < m) sol[bas[i]] = a[i][m + 1];
        }
        return {1, a[n][m + 1], sol};
    }
};
