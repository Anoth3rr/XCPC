struct SegTree {
    int n = 0;
    vector<Info> t;

    SegTree(const vector<Info> &a) {
        n = a.size() - 1;
        t.assign(2 * n, Info());
        for (int i = 1; i <= n; ++i) {
            t[n + i - 1] = a[i];
        }
        for (int p = n - 1; p; p--) {
            t[p] = t[p << 1] + t[p << 1 | 1];
        }
    }
    void modify(int x, const Info &v) {
        t[x += n - 1] = v;
        for (x >>= 1; x; x >>= 1) {
            t[x] = t[x << 1] + t[x << 1 | 1];
        }
    }
    Info ask(int l, int r) const {
        Info u, v;
        for (l += n - 1, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) u = u + t[l++];
            if (r & 1) v = t[--r] + v;
        }
        return u + v;
    }
};
