constexpr int N = 2000;
vector<vector<Z>> s1(N + 1, vector<Z>(N + 1));

void init() {
    s1[0][0] = 1;
    for (int i = 1; i <= N; i++) {
        for (int j = 1; j <= i; j++) {
            s1[i][j] = s1[i - 1][j - 1] + (i - 1) * s1[i - 1][j];
        }
    }
}
