struct KDT {
    static constexpr i128 inf = i128(1) << 120;
    struct node {
        array<int, 2> p{}, mn{}, mx{};
        int l = 0, r = 0, siz = 0, id = 0;
    };
    vector<node> t;
    int rt;
    KDT(const vector<array<int, 2>> &a) : t(a.size()) {
        int n = a.size() - 1;
        for (int i = 1; i <= n; ++i) t[i].p = a[i], t[i].id = i;
        auto build = [&](auto &&self, int l, int r, int d) -> int {
            if (l > r) return 0;
            int m = (l + r) / 2;
            nth_element(t.begin() + l, t.begin() + m, t.begin() + r + 1,
                [&](const node &a, const node &b) { return a.p[d] < b.p[d]; });
            t[m].l = self(self, l, m - 1, d ^ 1);
            t[m].r = self(self, m + 1, r, d ^ 1);
            t[m].mn = t[m].mx = t[m].p;
            t[m].siz = r - l + 1;
            for (int k : {t[m].l, t[m].r}) if (k) {
                for (int j = 0; j < 2; ++j) {
                    t[m].mn[j] = min(t[m].mn[j], t[k].mn[j]);
                    t[m].mx[j] = max(t[m].mx[j], t[k].mx[j]);
                }
            }
            return m;
        };
        rt = build(build, 1, n, 0);
    }
    i128 bound(int p, const array<int, 2> &a) const {
        if (!p) return inf;
        i128 ans = 0;
        for (int j = 0; j < 2; ++j) {
            i128 d = 0;
            if (a[j] < t[p].mn[j]) d = i128(t[p].mn[j]) - a[j];
            if (a[j] > t[p].mx[j]) d = i128(a[j]) - t[p].mx[j];
            ans += d * d;
        }
        return ans;
    }
    optional<i128> askNear(int x, int y, int ban = 0) const {
        array<int, 2> a = {x, y};
        i128 ans = inf;
        auto dfs = [&](auto &&self, int p) -> void {
            if (!p || bound(p, a) >= ans) return;
            if (t[p].id != ban) {
                i128 dx = i128(x) - t[p].p[0], dy = i128(y) - t[p].p[1];
                ans = min(ans, dx * dx + dy * dy);
            }
            int l = t[p].l, r = t[p].r;
            if (bound(l, a) > bound(r, a)) swap(l, r);
            self(self, l), self(self, r);
        };
        dfs(dfs, rt);
        if (ans == inf) return nullopt;
        return ans;
    }
    int ask(int x1, int y1, int x2, int y2) const {
        if (x1 > x2 || y1 > y2) return 0;
        auto dfs = [&](auto &&self, int p) -> int {
            if (!p) return 0;
            auto &u = t[p];
            if (u.mx[0] < x1 || x2 < u.mn[0] || u.mx[1] < y1 || y2 < u.mn[1]) return 0;
            if (x1 <= u.mn[0] && u.mx[0] <= x2 && y1 <= u.mn[1] && u.mx[1] <= y2) return u.siz;
            int ans = x1 <= u.p[0] && u.p[0] <= x2 && y1 <= u.p[1] && u.p[1] <= y2;
            return ans + self(self, u.l) + self(self, u.r);
        };
        return dfs(dfs, rt);
    }
};
