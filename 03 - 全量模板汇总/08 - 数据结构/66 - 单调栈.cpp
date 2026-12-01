auto monoStack(const vector<int> &a) {
    int n = a.size() - 1;
    vector<int> l(n + 1), r(n + 1, n + 1), st;
    for (int i = 1; i <= n; ++i) {
        while (st.size() && a[st.back()] >= a[i]) st.pop_back();
        l[i] = st.empty() ? 0 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n; i >= 1; --i) {
        while (st.size() && a[st.back()] > a[i]) st.pop_back();
        r[i] = st.empty() ? n + 1 : st.back();
        st.push_back(i);
    }
    return pair{l, r};
}
