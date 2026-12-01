struct Mo {
    struct Q {
        int l, r, id;
    };

    int n;
    vector<Q> q;

    explicit Mo(int n) : n(n) {}

    void ask(int l, int r) {
        int id = q.size();
        q.push_back({l, r, id});
    }

    template <class A, class C, class S, class R, class G, class B>
    auto solve(A add, C clr, S sav, R ud, G get, B bf) {
        using V = decay_t<decltype(get())>;
        int m = q.size();
        vector<V> ans(m);
        if (!m) return ans;
        int b = max<int>(1, sqrt(n));
        sort(q.begin(), q.end(), [b](const Q& x, const Q& y) {
            int a = (x.l - 1) / b, c = (y.l - 1) / b;
            if (a != c) return a < c;
            return x.r < y.r;
        });

        for (int p = 0; p < m;) {
            int k = (q[p].l - 1) / b, z = p;
            while (z < m && (q[z].l - 1) / b == k) ++z;
            int e = min<int>(n + 1, (k + 1) * b + 1);
            clr();
            int r = e - 1;
            for (int i = p; i < z; ++i) {
                auto [l, qr, id] = q[i];
                if (qr < e) {
                    ans[id] = bf(l, qr);
                    continue;
                }
                while (r < qr) add(++r);
                auto s = sav();
                for (int j = e - 1; j >= l; --j) add(j);
                ans[id] = get();
                ud(s);
            }
            p = z;
        }
        return ans;
    }
};
