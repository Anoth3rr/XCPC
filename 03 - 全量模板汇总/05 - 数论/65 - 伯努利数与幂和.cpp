constexpr int N = 2000;
vector<Z> b(N + 1), fac(N + 2), iv(N + 2);
void init() {
    fac[0] = 1;
    for (int i = 1; i <= N + 1; i++) fac[i] = fac[i - 1] * i;
    iv[N + 1] = fac[N + 1].inv();
    for (int i = N + 1; i; i--) iv[i - 1] = iv[i] * i;
    b[0] = 1;
    for (int i = 1; i <= N; i++) {
        Z s = 0;
        for (int j = 0; j < i; j++) s += fac[i + 1] * iv[j] * iv[i + 1 - j] * b[j];
        b[i] = -s / Z(i + 1);
    }
}
Z sum(int k, int n) {
    Z x = Z(n) + 1, s = 0, t = 0, p = 1;
    for (int j = k; j >= 0; j--) {
        Z c = fac[k + 1] * iv[j] * iv[k + 1 - j] * b[j];
        p *= x;
        s += c * p;
        t += c;
    }
    return (s - t) / Z(k + 1);
}
Z sum(int k, int l, int r) { return sum(k, r) - sum(k, l - 1); }
