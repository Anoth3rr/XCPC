bool iso(const vector<vector<int>> &g, const vector<vector<int>> &h) {
    if (g.size() != h.size()) return false;
    int n = g.size();
    n--;
    if (n <= 1) return true;
    auto cen = [&](const auto &e) {
        vector<int> deg(n + 1), r;
        queue<int> q;
        for (int u = 1; u <= n; u++) {
            deg[u] = e[u].size();
            if (deg[u] == 1) q.push(u);
        }
        int rem = n;
        while (rem > 2) {
            int cnt = q.size();
            rem -= cnt;
            while (cnt--) {
                int u = q.front();
                q.pop();
                for (int v : e[u]) if (--deg[v] == 1) q.push(v);
            }
        }
        while (q.size()) {
            r.push_back(q.front());
            q.pop();
        }
        return r;
    };
    auto a = cen(g), b = cen(h);
    if (a.size() != b.size()) return false;
    map<vector<int>, int> mp;
    auto get = [&](const auto &e, int rt) {
        vector<int> fa(n + 1), id(n + 1), ord{rt};
        for (int i = 0; i < ord.size(); i++) {
            int u = ord[i];
            for (int v : e[u]) if (v != fa[u]) {
                fa[v] = u;
                ord.push_back(v);
            }
        }
        for (int i = n - 1; i >= 0; i--) {
            int u = ord[i];
            vector<int> key;
            for (int v : e[u]) if (v != fa[u]) key.push_back(id[v]);
            sort(key.begin(), key.end());
            int x = mp.size() + 1;
            id[u] = mp.emplace(move(key), x).first->second;
        }
        return id[rt];
    };
    int x = get(g, a[0]);
    for (int rt : b) if (get(h, rt) == x) return true;
    return false;
}
