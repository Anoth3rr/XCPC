template<bool Min = true, bool Right = false> struct CartTree {
    int rt = 0;
    vector<int> lc, rc, fa;

    CartTree() = default;
    CartTree(const vector<int> &a) { build(a); }
    void build(const vector<int> &a) {
        int n = a.size() - 1;
        rt = 0;
        lc.assign(n + 1, 0);
        rc.assign(n + 1, 0);
        fa.assign(n + 1, 0);
        vector<int> st;
        for (int i = 1; i <= n; i++) {
            int x = 0;
            while (!st.empty()) {
                int j = st.back();
                bool pop = Min ? a[i] < a[j] : a[i] > a[j];
                if (Right && a[i] == a[j]) pop = true;
                if (!pop) break;
                x = j;
                st.pop_back();
            }
            if (st.empty()) rt = i;
            else fa[i] = st.back(), rc[st.back()] = i;
            if (x) lc[i] = x, fa[x] = i;
            st.push_back(i);
        }
    }
};
