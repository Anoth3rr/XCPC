constexpr int N = 5000000, M = 32768, K = 64;
vector<int> pri, pc(N + 1);
vector pre(K, vector<int>(M));
unordered_map<int, int> mp;
void init() {
    vector<bool> vis(N + 1);
    pri.clear();
    mp.clear();
    for (int i = 2; i <= N; i++) {
        if (!vis[i]) pri.push_back(i);
        for (int p : pri) {
            if (p > N / i) break;
            vis[p * i] = true;
            if (i % p == 0) break;
        }
        pc[i] = pc[i - 1] + !vis[i];
    }
    iota(pre[0].begin(), pre[0].end(), 0);
    for (int a = 1; a < K; a++)
        for (int x = 0; x < M; x++) pre[a][x] = pre[a - 1][x] - pre[a - 1][x / pri[a - 1]];
}
int phi(int x, int a) {
    if (!a || !x) return x;
    if (a < K && x < M) return pre[a][x];
    if (x <= pri[a - 1]) return 1;
    if (x <= N && pri[a - 1] > x / pri[a - 1]) return pc[x] - a + 1;
    return phi(x, a - 1) - phi(x / pri[a - 1], a - 1);
}
int getPi(int x) {
    if (x <= N) return pc[x];
    if (mp.count(x)) return mp[x];
    int t = cbrtl(x);
    while (i128(t + 1) * (t + 1) * (t + 1) <= x) t++;
    while (i128(t) * t * t > x) t--;
    int a = getPi(mysqrt(mysqrt(x))), b = getPi(mysqrt(x)), c = getPi(t);
    int r = phi(x, a) + (b + a - 2) * (b - a + 1) / 2;
    for (int i = a; i < b; i++) {
        int y = x / pri[i];
        r -= getPi(y);
        if (i < c) {
            int z = getPi(mysqrt(y));
            for (int j = i; j < z; j++) r -= getPi(y / pri[j]) - j;
        }
    }
    return mp[x] = r;
}
