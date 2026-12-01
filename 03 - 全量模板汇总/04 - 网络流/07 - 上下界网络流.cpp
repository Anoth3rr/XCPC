struct BoundFlow {
    int n, val = 0;
    vector<array<int, 4>> e;
    vector<int> ans;

    BoundFlow(int n) : n(n) {}
    int add(int u, int v, int lo, int hi) {
        e.push_back({u, v, lo, hi});
        return e.size() - 1;
    }
    bool solve(int s = 0, int t = 0) {
        ans.clear();
        val = 0;
        Flow<int> flow(n + 2);
        vector<int> bal(n + 1);
        int cap = 0;
        for (auto [u, v, lo, hi] : e) {
            flow.add(u, v, hi - lo);
            bal[u] -= lo;
            bal[v] += lo;
            cap += hi;
        }
        int m = e.size(), id = flow.ver.size();
        if (s) flow.add(t, s, cap);
        int ss = n + 1, tt = n + 2, need = 0;
        for (int u = 1; u <= n; u++) {
            if (bal[u] > 0) {
                flow.add(ss, u, bal[u]);
                need += bal[u];
            } else if (bal[u] < 0) {
                flow.add(u, tt, -bal[u]);
            }
        }
        if (flow.work(ss, tt) != need) return false;
        if (s) {
            val = flow.ver[id + 1].w;
            for (int i = id; i < flow.ver.size(); i++) flow.ver[i].w = 0;
            val += flow.work(s, t);
        }
        for (int i = 0; i < m; i++) ans.push_back(e[i][2] + flow.ver[2 * i + 1].w);
        return true;
    }
};
