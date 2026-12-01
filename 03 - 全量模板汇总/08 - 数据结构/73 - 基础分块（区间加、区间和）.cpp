struct Block {
    int n, len;
    vector<int> a, sum, tag;
    Block(const vector<int> &v) : n(v.size() - 1), len(sqrt(n) + 1), a(v),
        sum((n + len - 1) / len), tag(sum.size()) {
        for (int i = 1; i <= n; ++i) sum[id(i)] += a[i];
    }
    int id(int x) const { return (x - 1) / len; }
    int left(int k) const { return k * len + 1; }
    int right(int k) const { return min(n, (k + 1) * len); }

    void update(int l, int r, int v) {
        for (int k = id(l); k <= id(r); ++k) {
            int x = max(l, left(k)), y = min(r, right(k));
            sum[k] += (y - x + 1) * v;
            if (x == left(k) && y == right(k)) tag[k] += v;
            else for (int i = x; i <= y; ++i) a[i] += v;
        }
    }
    void modify(int x, int v) {
        int k = id(x);
        sum[k] += v - (a[x] + tag[k]);
        a[x] = v - tag[k];
    }
    int ask(int l, int r) const {
        int ans = 0;
        for (int k = id(l); k <= id(r); ++k) {
            int x = max(l, left(k)), y = min(r, right(k));
            if (x == left(k) && y == right(k)) ans += sum[k];
            else for (int i = x; i <= y; ++i) ans += a[i] + tag[k];
        }
        return ans;
    }
};
