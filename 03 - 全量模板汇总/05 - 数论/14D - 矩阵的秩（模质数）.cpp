int rk(vector<vector<int>> a, int m, int mod) {
    for (auto &v : a) v.push_back(0);
    vector<int> ans;
    return m - modGauss(move(a), m, mod, ans);
}
