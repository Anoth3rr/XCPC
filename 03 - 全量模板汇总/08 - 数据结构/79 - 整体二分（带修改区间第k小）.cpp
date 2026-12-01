struct KthModify {
    // 修改：(位置, 值, 增量, -1)；查询：(左端点, 右端点, k, 编号)
    struct E { int l, r, k, id; };
    int n, q = 0;
    vector<int> a, val;
    vector<E> e;

    KthModify(const vector<int> &a) : n(a.size() - 1), a(a) {
        for (int i = 1; i <= n; i++) {
            val.push_back(a[i]);
            e.push_back({i, a[i], 1, -1});
        }
    }
    void modify(int p, int x) {
        e.push_back({p, a[p], -1, -1});
        e.push_back({p, x, 1, -1});
        a[p] = x;
        val.push_back(x);
    }
    int ask(int l, int r, int k) {
        e.push_back({l, r, k, q});
        return q++;
    }
    vector<int> solve() const {
        vector<int> ans(q);
        if (!q) return ans;
        auto v = val;
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
        auto op = e;
        for (auto &x : op) {
            if (x.id < 0) x.r = lower_bound(v.begin(), v.end(), x.r) - v.begin();
        }
        vector<E> buf(op.size());
        BIT tr(n);
        auto dfs = [&](auto &&self, int l, int r, int lo, int hi) -> void {
            if (l > r) return;
            if (lo == hi) {
                for (int i = l; i <= r; i++) {
                    if (op[i].id >= 0) ans[op[i].id] = v[lo];
                }
                return;
            }
            int m = (lo + hi) / 2, x = l, y = r;
            for (int i = l; i <= r; i++) {
                auto z = op[i];
                bool left;
                if (z.id < 0) {
                    left = z.r <= m;
                    if (left) tr.add(z.l, z.k);
                } else {
                    int cnt = tr.ask(z.l, z.r);
                    left = z.k <= cnt;
                    if (!left) z.k -= cnt;
                }
                if (left) buf[x++] = z;
                else buf[y--] = z;
            }
            for (int i = l; i < x; i++) {
                if (buf[i].id < 0) tr.add(buf[i].l, -buf[i].k);
            }
            reverse(buf.begin() + x, buf.begin() + r + 1);
            copy(buf.begin() + l, buf.begin() + r + 1, op.begin() + l);
            self(self, l, x - 1, lo, m);
            self(self, x, r, m + 1, hi);
        };
        int len = op.size(), m = v.size();
        dfs(dfs, 0, len - 1, 0, m - 1);
        return ans;
    }
};
