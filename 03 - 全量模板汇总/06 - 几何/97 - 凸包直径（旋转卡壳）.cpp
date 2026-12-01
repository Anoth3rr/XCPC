template<class T>
auto diam2(const vector<Point<T>> &p) {
    using W = conditional_t<is_floating_point_v<T>, ld, i128>;
    int n = p.size();
    if (n <= 1) return tuple<W, int, int>{0, n - 1, n - 1};
    auto vec = [&](int i, int j) {
        return Point<W>{W(p[j].x) - p[i].x, W(p[j].y) - p[i].y};
    };
    W ans = 0;
    int x = 0, y = 1;
    auto upd = [&](int i, int j) {
        auto v = vec(i, j);
        W d = dot(v, v);
        if (d > ans) ans = d, x = i, y = j;
    };
    for (int i = 0, j = 1; i < n; i++) {
        int k = (i + 1) % n;
        auto v = vec(i, k);
        while (cross(v, vec(j, (j + 1) % n)) > 0) j = (j + 1) % n;
        upd(i, j), upd(k, j);
    }
    return tuple<W, int, int>{ans, x, y};
}
