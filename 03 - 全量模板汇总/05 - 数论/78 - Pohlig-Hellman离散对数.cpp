int ph(int g, int h, int p, const vector<pii> &fac) {
    g %= p;
    h %= p;
    if (g < 0) g += p;
    if (h < 0) h += p;
    if (!g || !h) return -1;
    int ord = p - 1, ans = 0, mod = 1;
    for (auto [q, e] : fac) {
        int a = power(g, ord / q, p), b = mysqrt(q) + 1, v = 1;
        unordered_map<int, int> mp;
        for (int j = 0; j < b; j++) {
            mp.emplace(v, j);
            v = mul(v, a, p);
        }
        int step = power(a, (q - b % q) % q, p);
        auto log = [&](int x) {
            for (int i = 0; i <= b; i++, x = mul(x, step, p)) {
                auto it = mp.find(x);
                if (it != mp.end() && i * b + it->second < q) return i * b + it->second;
            }
            return -1LL;
        };
        int x = 0, pw = 1;
        for (int i = 0; i < e; i++) {
            int v = mul(h, power(g, (ord - x) % ord, p), p);
            int d = log(power(v, ord / (pw * q), p));
            if (d < 0) return -1;
            x += d * pw;
            pw *= q;
        }
        int u;
        exgcd(mod, pw, u, v);
        int k = mul((x - ans) % pw, u, pw);
        ans += i128(mod) * k;
        mod *= pw;
    }
    return ans;
}
int ph(int g, int h, int p) {
    vector<pii> fac;
    int n = p - 1;
    for (int q = 2; q <= n / q; q++) if (n % q == 0) {
        int e = 0;
        do n /= q, e++; while (n % q == 0);
        fac.push_back({q, e});
    }
    if (n > 1) fac.push_back({n, 1});
    return ph(g, h, p, fac);
}
