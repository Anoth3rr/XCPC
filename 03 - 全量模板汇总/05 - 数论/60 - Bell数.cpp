constexpr int N = 5000;
vector<Z> bell(N + 1);

void init() {
    vector<Z> f(N + 1);
    f[0] = bell[0] = 1;
    for (int i = 1; i <= N; i++) {
        bell[i] = 0;
        for (int j = i; j >= 1; j--) {
            f[j] = f[j - 1] + j * f[j];
            bell[i] += f[j];
        }
        f[0] = 0;
    }
}
