template<class T, class Op> struct DST {
    vector<T> a;
    vector<vector<T>> st;

    DST(const vector<T> &v) : a(v.begin() + 1, v.end()) {
        int n = a.size(), lg = n <= 1 ? 0 : __lg(n - 1) + 1;
        st.assign(lg, a);
        for (int k = 0; k < lg; ++k) {
            int h = 1LL << k;
            for (int l = 0; l < n; l += h * 2) {
                int m = min(l + h, n), r = min(l + h * 2, n);
                for (int i = m - 2; i >= l; --i) {
                    st[k][i] = Op{}(a[i], st[k][i + 1]);
                }
                for (int i = m + 1; i < r; ++i) {
                    st[k][i] = Op{}(st[k][i - 1], a[i]);
                }
            }
        }
    }
    T ask(int l, int r) const {
        --l, --r;
        if (l == r) return a[l];
        int k = __lg(l ^ r);
        return Op{}(st[k][l], st[k][r]);
    }
};
