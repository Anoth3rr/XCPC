template <class S> vector<pii> duval(const S& s) {
    int n = s.size();
    vector<pii> a;
    for (int i = 0; i < n;) {
        int j = i + 1, k = i;
        while (j < n && s[k] <= s[j]) {
            if (s[k] < s[j])
                k = i;
            else
                ++k;
            ++j;
        }
        int w = j - k;
        while (i <= k) {
            a.push_back({i, i + w});
            i += w;
        }
    }
    return a;
}
