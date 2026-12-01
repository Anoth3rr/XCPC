constexpr int N = 1E5;
vector<Z> part(N + 1);

void init() {
    part[0] = 1;
    for (int i = 1; i <= N; i++) {
        part[i] = 0;
        for (int k = 1; k * (3 * k - 1) / 2 <= i; k++) {
            int a = k * (3 * k - 1) / 2, b = a + k;
            Z t = part[i - a];
            if (b <= i) t += part[i - b];
            part[i] += k & 1 ? t : -t;
        }
    }
}
