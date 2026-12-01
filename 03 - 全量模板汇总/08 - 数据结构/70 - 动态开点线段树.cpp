struct SegTree {
    struct node {
        int l = 0, r = 0, sum = 0, tag = 0;
    };
    int lo, hi, rt = 0;
    vector<node> t = {{}};
    SegTree(int lo, int hi) : lo(lo), hi(hi) {}

    int update(int p, int l, int r, int x, int y, int v) {
        if (!p) {
            p = t.size();
            t.push_back({});
        }
        if (x <= l && r <= y) {
            t[p].sum += (r - l + 1) * v;
            t[p].tag += v;
            return p;
        }
        int m = l + (r - l) / 2;
        if (x <= m) t[p].l = update(t[p].l, l, m, x, y, v);
        if (m < y) t[p].r = update(t[p].r, m + 1, r, x, y, v);
        t[p].sum = t[t[p].l].sum + t[t[p].r].sum + (r - l + 1) * t[p].tag;
        return p;
    }
    int ask(int p, int l, int r, int x, int y, int v) const {
        if (!p) return (min(r, y) - max(l, x) + 1) * v;
        if (x <= l && r <= y) return t[p].sum + (r - l + 1) * v;
        int m = l + (r - l) / 2, ans = 0;
        v += t[p].tag;
        if (x <= m) ans += ask(t[p].l, l, m, x, y, v);
        if (m < y) ans += ask(t[p].r, m + 1, r, x, y, v);
        return ans;
    }
    void update(int l, int r, int v) { rt = update(rt, lo, hi, l, r, v); }
    int ask(int l, int r) const { return ask(rt, lo, hi, l, r, 0); }
};
