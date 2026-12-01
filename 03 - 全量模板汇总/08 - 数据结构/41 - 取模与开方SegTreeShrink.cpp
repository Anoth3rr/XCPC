template<class T> T isqrt(T n) { // n >= 0
    T x = sqrt(n); // 兼容 __int128 需要更换为 sqrtl
    while (x + 1 <= n / (x + 1)) ++x;
    while (x && x > n / x) --x;
    return x;
}

struct SegTree {
    int n;
    vector<int> sum, mx;

    SegTree(const vector<int> &a) : n(a.size() - 1), sum(4 * n + 4), mx(4 * n + 4) {
        build(1, 1, n, a);
    }

    void modify(int x, int v) { modify(1, 1, n, x, v); }
    void mod(int l, int r, int v) { mod(1, 1, n, l, r, v); }
    void sqrt(int l, int r) { sqrt(1, 1, n, l, r); }
    int ask(int l, int r) { return ask(1, 1, n, l, r); }

private:
    void build(int p, int l, int r, const vector<int> &a) {
        if (l == r) return sum[p] = mx[p] = a[l], void();
        int m = (l + r) / 2;
        build(p << 1, l, m, a);
        build(p << 1 | 1, m + 1, r, a);
        pull(p);
    }
    void pull(int p) {
        sum[p] = sum[p << 1] + sum[p << 1 | 1];
        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }
    void modify(int p, int l, int r, int x, int v) {
        if (l == r) return sum[p] = mx[p] = v, void();
        int m = (l + r) / 2;
        if (x <= m) modify(p << 1, l, m, x, v);
        else modify(p << 1 | 1, m + 1, r, x, v);
        pull(p);
    }
    void mod(int p, int l, int r, int x, int y, int v) {
        if (mx[p] < v) return; // 整段取模后不变
        if (l == r) return sum[p] %= v, mx[p] = sum[p], void();
        int m = (l + r) / 2;
        if (x <= m) mod(p << 1, l, m, x, y, v);
        if (m < y) mod(p << 1 | 1, m + 1, r, x, y, v);
        pull(p);
    }
    void sqrt(int p, int l, int r, int x, int y) {
        if (mx[p] <= 1) return; // 0、1 开方后不变
        if (l == r) return sum[p] = mx[p] = isqrt(sum[p]), void();
        int m = (l + r) / 2;
        if (x <= m) rangeSqrt(p << 1, l, m, x, y);
        if (m < y) rangeSqrt(p << 1 | 1, m + 1, r, x, y);
        pull(p);
    }
    int rangeSum(int p, int l, int r, int x, int y) {
        if (x <= l && r <= y) return sum[p];
        int m = (l + r) / 2;
        int ans = 0;
        if (x <= m) ans += rangeSum(p << 1, l, m, x, y);
        if (m < y) ans += rangeSum(p << 1 | 1, m + 1, r, x, y);
        return ans;
    }
};
