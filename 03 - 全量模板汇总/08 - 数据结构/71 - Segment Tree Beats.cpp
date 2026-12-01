struct SegTree {
    static constexpr int inf = (1LL << 60);
    struct node {
        int sum = 0, mx = -inf, se = -inf, cmx = 0;
        int mn = inf, ne = inf, cmn = 0, tag = 0;
    };
    int n;
    vector<node> t;
    SegTree(const vector<int> &a) : n(a.size() - 1), t(n * 4 + 4) {
        auto build = [&](auto &&self, int p, int l, int r) -> void {
            if (l == r) {
                t[p] = {a[l], a[l], -inf, 1, a[l], inf, 1, 0};
                return;
            }
            int m = (l + r) / 2;
            self(self, p << 1, l, m);
            self(self, p << 1 | 1, m + 1, r);
            pull(p);
        };
        build(build, 1, 1, n);
    }
    void pull(int p) {
        auto &u = t[p];
        auto &a = t[p << 1], &b = t[p << 1 | 1];
        u.sum = a.sum + b.sum;
        u.mx = max(a.mx, b.mx), u.mn = min(a.mn, b.mn);
        u.se = -inf, u.ne = inf, u.cmx = u.cmn = 0;
        for (int k : {p << 1, p << 1 | 1}) {
            auto &v = t[k];
            if (v.mx == u.mx) u.cmx += v.cmx, u.se = max(u.se, v.se);
            else u.se = max(u.se, v.mx);
            if (v.mn == u.mn) u.cmn += v.cmn, u.ne = min(u.ne, v.ne);
            else u.ne = min(u.ne, v.mn);
        }
    }
    void add(int p, int len, int v) {
        auto &u = t[p];
        u.sum += len * v, u.tag += v;
        u.mx += v, u.mn += v;
        if (u.se != -inf) u.se += v;
        if (u.ne != inf) u.ne += v;
    }
    void cap(int p, int v) { // se < v < mx
        auto &u = t[p];
        u.sum += (v - u.mx) * u.cmx;
        if (u.mn == u.mx) u.mn = v;
        else if (u.ne == u.mx) u.ne = v;
        u.mx = v;
    }
    void floor(int p, int v) { // mn < v < ne
        auto &u = t[p];
        u.sum += (v - u.mn) * u.cmn;
        if (u.mx == u.mn) u.mx = v;
        else if (u.se == u.mn) u.se = v;
        u.mn = v;
    }
    void push(int p, int l, int r) {
        int m = (l + r) / 2;
        if (t[p].tag) {
            add(p << 1, m - l + 1, t[p].tag);
            add(p << 1 | 1, r - m, t[p].tag);
            t[p].tag = 0;
        }
        for (int k : {p << 1, p << 1 | 1}) {
            if (t[k].mx > t[p].mx) cap(k, t[p].mx);
            if (t[k].mn < t[p].mn) floor(k, t[p].mn);
        }
    }
    void update(int p, int l, int r, int x, int y, int v, int op) {
        if (op == 1 && t[p].mx <= v) return;
        if (op == 2 && t[p].mn >= v) return;
        if (x <= l && r <= y) {
            if (op == 0) return add(p, r - l + 1, v);
            if (op == 1 && t[p].se < v) return cap(p, v);
            if (op == 2 && t[p].ne > v) return floor(p, v);
        }
        push(p, l, r);
        int m = (l + r) / 2;
        if (x <= m) update(p << 1, l, m, x, y, v, op);
        if (m < y) update(p << 1 | 1, m + 1, r, x, y, v, op);
        pull(p);
    }
    int ask(int p, int l, int r, int x, int y, int op) {
        if (x <= l && r <= y) {
            return op == 0 ? t[p].sum : (op == 1 ? t[p].mn : t[p].mx);
        }
        push(p, l, r);
        int m = (l + r) / 2;
        if (y <= m) return ask(p << 1, l, m, x, y, op);
        if (m < x) return ask(p << 1 | 1, m + 1, r, x, y, op);
        int a = ask(p << 1, l, m, x, y, op);
        int b = ask(p << 1 | 1, m + 1, r, x, y, op);
        return op == 0 ? a + b : (op == 1 ? min(a, b) : max(a, b));
    }
    void update(int l, int r, int v) { update(1, 1, n, l, r, v, 0); }
    void chmin(int l, int r, int v) { update(1, 1, n, l, r, v, 1); }
    void chmax(int l, int r, int v) { update(1, 1, n, l, r, v, 2); }
    int askSum(int l, int r) { return ask(1, 1, n, l, r, 0); }
    int askMin(int l, int r) { return ask(1, 1, n, l, r, 1); }
    int askMax(int l, int r) { return ask(1, 1, n, l, r, 2); }
};
