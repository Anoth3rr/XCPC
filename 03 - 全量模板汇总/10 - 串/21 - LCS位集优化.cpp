int lcs(const string &a, const string &b) {
    if (a.size() < b.size()) return lcs(b, a);
    int m = b.size(), z = (m + 63) / 64;
    if (!m) return 0;
    vector<vector<u64>> p(256, vector<u64>(z));
    for (int i = 0; i < m; i++)
        p[(unsigned char)b[i]][i / 64] |= u64(1) << (i % 64);
    vector<u64> s(z);
    for (unsigned char c : a) {
        u64 q = 1, br = 0;
        for (int i = 0; i < z; i++) {
            u64 x = s[i] | p[c][i], y = (s[i] << 1) | q;
            u64 d = x - y - br;
            br = x < y || (br && x == y);
            q = s[i] >> 63;
            s[i] = x & ~d;
        }
    }
    int ans = 0;
    for (u64 x : s) ans += __builtin_popcountll(x);
    return ans;
}
