template <class T, class Go, class G>
T digit(int n, int sc, int st, Go go, G ok) {
    if (n < 0) return T{};
    vector<int> d;
    do {
        d.push_back(n % 10);
        n /= 10;
    } while (n);
    reverse(d.begin(), d.end());

    int m = d.size();
    vector f(m + 1, vector<T>(sc));
    vector vis(m + 1, vector<char>(sc));
    auto dfs = [&](auto&& rec, int p, int s, bool lim) -> T {
        if (p == m) return T(ok(s));
        if (!lim && vis[p][s]) return f[p][s];
        int up = lim ? d[p] : 9;
        T r{};
        for (int x = 0; x <= up; ++x) {
            int t = go(s, x);
            if (t < 0) continue;
            r += rec(rec, p + 1, t, lim && x == up);
        }
        if (!lim) vis[p][s] = 1, f[p][s] = r;
        return r;
    };
    return dfs(dfs, 0, st, true);
}

template <class T, class Go, class G>
T digit(int l, int r, int sc, int st, Go go, G ok) {
    T x = digit<T>(r, sc, st, go, ok);
    return x - digit<T>(l - 1, sc, st, go, ok);
}
