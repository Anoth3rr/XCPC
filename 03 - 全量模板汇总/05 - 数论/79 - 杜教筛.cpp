constexpr int N = 5E5;
vector<Z> pre(N + 1);
unordered_map<int, Z> sMu;

void init() {
    vector<int> mu(N + 1), prime;
    vector<bool> vis(N + 1);
    mu[1] = 1;
    for (int i = 2; i <= N; i++) {
        if (!vis[i]) {
            prime.push_back(i);
            mu[i] = -1;
        }
        for (int p : prime) {
            if (p > N / i) break;
            int j = i * p;
            vis[j] = true;
            if (i % p == 0) break;
            mu[j] = -mu[i];
        }
    }
    pre[0] = 0;
    for (int i = 1; i <= N; i++) pre[i] = pre[i - 1] + mu[i];
    sMu.clear();
}

Z getMu(int n) {
    if (n <= N) return pre[n];
    if (auto it = sMu.find(n); it != sMu.end()) return it->second;
    Z ans = 1;
    for (int l = 2, r; l <= n; l = r + 1) {
        r = n / (n / l);
        ans -= Z(r - l + 1) * getMu(n / l);
        if (r == n) break;
    }
    return sMu[n] = ans;
}
