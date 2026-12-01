template<class F> ld simpson(F f, ld l, ld r, ld eps = 1e-10L, int dep = 30) {
    if (l == r) return 0;
    if (l > r) return -simpson(f, r, l, eps, dep);
    auto calc = [](ld a, ld b, ld x, ld y, ld z) {
        return (b - a) * (x + 4 * y + z) / 6;
    };
    auto dfs = [&](auto &&self, ld a, ld b, ld x, ld y, ld z, ld s, ld e, int d) -> ld {
        ld m = (a + b) / 2, u = f((a + m) / 2), v = f((m + b) / 2);
        ld p = calc(a, m, x, u, y), q = calc(m, b, y, v, z);
        ld err = p + q - s;
        if (!d || fabsl(err) <= 15 * e) return p + q + err / 15;
        return self(self, a, m, x, u, y, p, e / 2, d - 1)
             + self(self, m, b, y, v, z, q, e / 2, d - 1);
    };
    ld x = f(l), y = f((l + r) / 2), z = f(r);
    return dfs(dfs, l, r, x, y, z, calc(l, r, x, y, z), eps, dep);
}
