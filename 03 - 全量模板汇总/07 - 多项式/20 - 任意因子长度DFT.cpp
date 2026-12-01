template<int G = 3> void dft(vector<Z> &a, bool iv = false) {
    int n = a.size();
    if (n <= 1) return;
    assert((Z::getMod() - 1) % n == 0);
    if (!(n & (n - 1))) return Poly<G>::ntt(a, iv);
    int r = 2;
    while (r <= n / r && n % r) r++;
    if (n % r) r = n;
    Z w = power(Z(G), (Z::getMod() - 1) / n);
    if (iv) w = w.inv();
    if (r == n) {
        vector<Z> b(n);
        Z q = 1;
        for (int i = 0; i < n; i++, q *= w) {
            Z z = 1;
            for (int j = 0; j < n; j++, z *= q) b[i] += a[j] * z;
        }
        if (iv) {
            Z z = Z(n).inv();
            for (auto &x : b) x *= z;
        }
        a.swap(b);
        return;
    }
    int m = n / r;
    vector<Z> b(n), t(r);
    for (int x = 0; x < m; x++) {
        for (int y = 0; y < r; y++) t[y] = a[x + m * y];
        dft<G>(t, iv);
        for (int y = 0; y < r; y++) b[y * m + x] = t[y];
    }
    t.resize(m);
    Z q = 1;
    for (int y = 0; y < r; y++, q *= w) {
        Z z = 1;
        for (int x = 0; x < m; x++, z *= q) t[x] = b[y * m + x] * z;
        dft<G>(t, iv);
        for (int x = 0; x < m; x++) a[y + r * x] = t[x];
    }
}
