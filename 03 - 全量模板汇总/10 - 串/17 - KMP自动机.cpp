template<int A = 26, char F = 'a'> struct KMP {
    int n;
    vector<int> pi;
    vector<array<int, A>> to;
    KMP(const string &s) : n(s.size()), pi(n), to(n + 1) {
        for (int i = 1, j = 0; i < n; i++) {
            while (j && s[i] != s[j]) j = pi[j - 1];
            if (s[i] == s[j]) j++;
            pi[i] = j;
        }
        for (int i = 0; i <= n; i++) {
            for (int c = 0; c < A; c++) {
                if (i < n && s[i] == F + c) to[i][c] = i + 1;
                else to[i][c] = i ? to[pi[i - 1]][c] : 0;
            }
        }
    }
    int next(int u, char c) const { return to[u][c - F]; }
};
