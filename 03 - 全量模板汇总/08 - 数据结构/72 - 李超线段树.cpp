struct LiChao {
    static constexpr i128 inf = i128(1) << 120;
    struct Line {
        int k = 0, b = 0;
        i128 at(int x) const { return i128(k) * x + b; }
    };
    struct node {
        Line f;
        int l = 0, r = 0;
        bool has = false;
    };
    int lo, hi, rt = 0;
    vector<node> t = {{}};
    LiChao(int lo, int hi) : lo(lo), hi(hi) {}
    int make() {
        t.push_back({});
        return t.size() - 1;
    }
    int insert(int p, int l, int r, Line f) {
        if (!p) p = make();
        if (!t[p].has) {
            t[p].f = f, t[p].has = true;
            return p;
        }
        int m = l + (r - l) / 2;
        if (f.at(m) < t[p].f.at(m)) swap(f, t[p].f);
        if (l == r) return p;
        if (f.at(l) < t[p].f.at(l)) t[p].l = insert(t[p].l, l, m, f);
        else if (f.at(r) < t[p].f.at(r)) t[p].r = insert(t[p].r, m + 1, r, f);
        return p;
    }
    int insert(int p, int l, int r, int x, int y, Line f) {
        if (x <= l && r <= y) return insert(p, l, r, f);
        if (!p) p = make();
        int m = l + (r - l) / 2;
        if (x <= m) t[p].l = insert(t[p].l, l, m, x, y, f);
        if (m < y) t[p].r = insert(t[p].r, m + 1, r, x, y, f);
        return p;
    }
    i128 ask(int p, int l, int r, int x) const {
        if (!p) return inf;
        i128 ans = t[p].has ? t[p].f.at(x) : inf;
        if (l == r) return ans;
        int m = l + (r - l) / 2;
        if (x <= m) return min(ans, ask(t[p].l, l, m, x));
        return min(ans, ask(t[p].r, m + 1, r, x));
    }
    void add(int k, int b) { rt = insert(rt, lo, hi, {k, b}); }
    void addSeg(int k, int b, int l, int r) { rt = insert(rt, lo, hi, l, r, {k, b}); }
    i128 ask(int x) const { return ask(rt, lo, hi, x); }
};
