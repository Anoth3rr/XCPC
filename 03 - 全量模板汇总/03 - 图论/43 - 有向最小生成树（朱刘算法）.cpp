struct DMST {
    struct Edge {
        int u, v;
        int w;
    };

    int n;
    vector<Edge> e;
    static constexpr int inf = 1LL << 60;
    DMST(int n) : n(n) {}

    void add(int u, int v, int w) {
        e.push_back({u - 1, v - 1, w});
    }

    bool work(int rt, int &res) const {
        res = 0;
        rt--;
        int z = n, r = rt;
        vector<Edge> a = e;
        int ans = 0;
        while (true) {
            vector<int> in(z, inf);
            vector<int> pre(z, -1);
            for (auto [u, v, w] : a) {
                if (u != v && w < in[v]) in[v] = w, pre[v] = u;
            }
            in[r] = 0;
            for (int i = 0; i < z; ++i) {
                if (in[i] == inf) return false;
                ans += in[i];
            }

            int cnt = 0;
            vector<int> id(z, -1), vis(z, -1);
            for (int i = 0; i < z; ++i) {
                int v = i;
                while (vis[v] != i && id[v] == -1 && v != r) vis[v] = i, v = pre[v];
                if (v == r || id[v] != -1) continue;
                for (int u = pre[v]; u != v; u = pre[u]) id[u] = cnt;
                id[v] = cnt++;
            }
            if (!cnt) break;
            for (int i = 0; i < z; ++i) if (id[i] == -1) id[i] = cnt++;

            vector<Edge> b;
            b.reserve(a.size());
            for (auto [u, v, w] : a) {
                int x = id[u], y = id[v];
                if (x != y) b.push_back({x, y, w - in[v]});
            }
            r = id[r], z = cnt, a.swap(b);
        }
        res = ans;
        return true;
    }
};
