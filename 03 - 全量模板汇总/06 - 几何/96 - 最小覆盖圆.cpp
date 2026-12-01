pair<Point<ld>, ld> minCir(vector<Point<ld>> a) {
    if (a.empty()) return {{}, 0};
    static mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    shuffle(a.begin(), a.end(), rng);
    Point<ld> o = a[0];
    ld r = 0;
    auto out = [&](Point<ld> p) { return dis(p, o) > r + EPS; };
    auto two = [&](Point<ld> p, Point<ld> q) {
        o = p + (q - p) / 2;
        r = dis(p, q) / 2;
    };
    auto three = [&](Point<ld> p, Point<ld> q, Point<ld> s) {
        auto u = q - p, v = s - p;
        ld d = 2 * cross(u, v);
        if (d == 0) {
            two(p, q);
            for (auto [a, b] : {pair{p, s}, pair{q, s}}) {
                if (dis(a, b) > 2 * r) two(a, b);
            }
        } else {
            ld x = dot(u, u), y = dot(v, v);
            o = p + Point<ld>{(v.y * x - u.y * y) / d, (u.x * y - v.x * x) / d};
            r = dis(o, p);
        }
    };
    for (int i = 1; i < a.size(); i++) if (out(a[i])) {
        o = a[i], r = 0;
        for (int j = 0; j < i; j++) if (out(a[j])) {
            two(a[i], a[j]);
            for (int k = 0; k < j; k++) {
                if (out(a[k])) three(a[i], a[j], a[k]);
            }
        }
    }
    for (auto p : a) r = max(r, dis(p, o));
    return {o, r};
}
