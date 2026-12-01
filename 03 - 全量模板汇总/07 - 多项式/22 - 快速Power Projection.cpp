template<int G = 3> vector<Z> project(vector<Z> f, vector<Z> g, int n, int m) {
    f.resize(n + 1);
    g.resize(n + 1);
    vector<vector<Z>> p{f}, q(2, vector<Z>(n + 1));
    q[0][0] = 1;
    for (int i = 0; i <= n; i++) q[1][i] = -g[i];
    while (n) {
        int len = 2 * n + 1;
        auto pack = [&](const vector<vector<Z>> &a, bool neg) {
            vector<Z> r(a.size() * len);
            for (int j = 0; j < a.size(); j++)
                for (int i = 0; i <= n; i++) r[j * len + i] = neg && (i & 1) ? -a[j][i] : a[j][i];
            return r;
        };
        auto c = pack(q, true);
        auto a = Poly<G>::mul(pack(p, false), c);
        auto b = Poly<G>::mul(pack(q, false), c);
        int x = min<int>(m + 1, p.size() + q.size() - 1);
        int y = min<int>(m + 1, q.size() * 2 - 1);
        vector np(x, vector<Z>(n / 2 + 1)), nq(y, vector<Z>(n / 2 + 1));
        for (int j = 0; j < x; j++)
            for (int i = 0; i <= n / 2; i++) np[j][i] = a[j * len + 2 * i + (n & 1)];
        for (int j = 0; j < y; j++)
            for (int i = 0; i <= n / 2; i++) nq[j][i] = b[j * len + 2 * i];
        p.swap(np);
        q.swap(nq);
        n /= 2;
    }
    vector<Z> a(p.size()), b(q.size());
    for (int i = 0; i < p.size(); i++) a[i] = p[i][0];
    for (int i = 0; i < q.size(); i++) b[i] = q[i][0];
    auto r = Poly<G>::mul(a, Poly<G>::inv(b, m + 1));
    r.resize(m + 1);
    return r;
}
