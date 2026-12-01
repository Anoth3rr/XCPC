constexpr int N = 5E5;
vector<Z> der(N + 1);

void init() {
    der[0] = 1;
    if (N) der[1] = 0;
    for (int i = 2; i <= N; i++) {
        der[i] = (i - 1) * (der[i - 1] + der[i - 2]);
    }
}
