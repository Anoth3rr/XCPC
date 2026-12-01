template<class T> struct Matrix {
    int n, m;
    vector<vector<T>> a;
    Matrix(int n, int m) : n(n), m(m), a(n + 1, vector<T>(m + 1)) {}
    vector<T> &operator[](int i) { return a[i]; }
    const vector<T> &operator[](int i) const { return a[i]; }

    static Matrix unit(int n) {
        Matrix r(n, n);
        for (int i = 1; i <= n; i++) r[i][i] = 1;
        return r;
    }
    Matrix trans() const {
        Matrix r(m, n);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) r[j][i] = a[i][j];
        return r;
    }
    Matrix &operator+=(const Matrix &b) {
        assert(n == b.n && m == b.m);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) a[i][j] += b[i][j];
        return *this;
    }
    Matrix &operator-=(const Matrix &b) {
        assert(n == b.n && m == b.m);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) a[i][j] -= b[i][j];
        return *this;
    }
    Matrix &operator*=(T x) {
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++) a[i][j] *= x;
        return *this;
    }
    friend Matrix operator+(Matrix a, const Matrix &b) { a += b; return a; }
    friend Matrix operator-(Matrix a, const Matrix &b) { a -= b; return a; }
    friend Matrix operator*(Matrix a, T x) { a *= x; return a; }
    friend Matrix operator*(T x, Matrix a) { a *= x; return a; }

    Matrix operator*(const Matrix &b) const {
        assert(m == b.n);
        Matrix c(n, b.m);
        for (int i = 1; i <= n; i++)
            for (int k = 1; k <= m; k++)
                for (int j = 1; j <= b.m; j++)
                    c[i][j] += a[i][k] * b[k][j];
        return c;
    }
    Matrix &operator*=(const Matrix &b) { return *this = *this * b; }
    Matrix pow(int k) const {
        assert(n == m && k >= 0);
        Matrix b = *this, r = unit(n);
        while (k) {
            if (k & 1) r *= b;
            k >>= 1;
            if (k) b *= b;
        }
        return r;
    }
    Matrix sum(int k) const {
        assert(n == m && k >= 0);
        Matrix b = *this, c = unit(n), p = unit(n), r(n, n);
        while (k) {
            if (k & 1) {
                r += p * c;
                if (k > 1) p *= b;
            }
            k >>= 1;
            if (k) {
                c += b * c;
                if (k > 1) b *= b;
            }
        }
        return r;
    }
};
