int mysqrt(int a, int p) {
    a %= p;
    if (a < 0) a += p;
    if (a == 0 || p == 2) return a;
    if (power(a, (p - 1) / 2, p) != 1) return -1;
    if (p % 4 == 3) {
        int x = power(a, p / 4 + 1, p);
        return min(x, p - x);
    }
    int q = p - 1, s = 0;
    while (q % 2 == 0) q /= 2, s++;
    int z = 2;
    while (power(z, (p - 1) / 2, p) == 1) z++;
    int x = power(a, (q + 1) / 2, p);
    int b = power(a, q, p), c = power(z, q, p);
    while (b != 1) {
        int i = 0;
        for (int v = b; v != 1; v = mul(v, v, p)) i++;
        int t = power(c, 1LL << (s - i - 1), p);
        x = mul(x, t, p);
        c = mul(t, t, p);
        b = mul(b, c, p);
        s = i;
    }
    return min(x, p - x);
}
