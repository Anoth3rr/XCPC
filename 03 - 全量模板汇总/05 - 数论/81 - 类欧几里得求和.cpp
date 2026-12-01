i128 floorSum(int n, int m, int a, int b) {
    i128 ans = 0;
    auto norm = [&](int &x) {
        int q = x / m;
        x %= m;
        if (x < 0) x += m, q--;
        return q;
    };
    while (true) {
        ans += i128(n) * (n - 1) / 2 * norm(a) + i128(n) * norm(b);
        i128 y = i128(a) * n + b;
        if (y < m) break;
        n = y / m;
        b = y % m;
        swap(a, m);
    }
    return ans;
}
