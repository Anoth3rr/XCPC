struct PresidentTree {
    struct Info {
        int cnt = 0, sum = 0;
        Info operator+(const Info &b) const { return {cnt + b.cnt, sum + b.sum}; }
    };
    struct node {
        int l = 0, r = 0, cnt = 0, sum = 0;
    };
    int lo, hi;
    vector<node> t = {{}};
    vector<int> root = {0};
    PresidentTree(int lo, int hi) : lo(lo), hi(hi) {}

    int modify(int p, int l, int r, int x, int v) {
        int k = t.size();
        node u = t[p];
        t.push_back(u);
        ++t[k].cnt, t[k].sum += v;
        if (l == r) return k;
        int m = l + (r - l) / 2;
        if (x <= m) t[k].l = modify(t[k].l, l, m, x, v);
        else t[k].r = modify(t[k].r, m + 1, r, x, v);
        return k;
    }
    void add(int x, int v) {
        int p = modify(root.back(), lo, hi, x, v);
        root.push_back(p);
    }
    void add(int x) { add(x, x); }
    Info ask(int u, int v, int l, int r, int x, int y) const {
        if (y < l || r < x) return {};
        if (x <= l && r <= y) return {t[v].cnt - t[u].cnt, t[v].sum - t[u].sum};
        int m = l + (r - l) / 2;
        return ask(t[u].l, t[v].l, l, m, x, y)
             + ask(t[u].r, t[v].r, m + 1, r, x, y);
    }
    int kth(int u, int v, int l, int r, int k) const {
        if (l == r) return l;
        int cnt = t[t[v].l].cnt - t[t[u].l].cnt;
        int m = l + (r - l) / 2;
        if (k <= cnt) return kth(t[u].l, t[v].l, l, m, k);
        return kth(t[u].r, t[v].r, m + 1, r, k - cnt);
    }
    Info ask(int l, int r, int x, int y) const {
        if (l > r || x > y) return {};
        return ask(root[l - 1], root[r], lo, hi, x, y);
    }
    int kth(int l, int r, int k) const {
        return kth(root[l - 1], root[r], lo, hi, k);
    }
};
