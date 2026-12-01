vector<int> prufer(const vector<vector<int>> &g) {
    int n = g.size();
    n--;
    if (n <= 2) return {};
    vector<int> deg(n + 1), p;
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int u = 1; u <= n; u++) {
        deg[u] = g[u].size();
        if (deg[u] == 1) pq.push(u);
    }
    for (int i = 0; i < n - 2; i++) {
        int u = pq.top();
        pq.pop();
        for (int v : g[u]) if (deg[v]) {
            p.push_back(v);
            if (--deg[v] == 1) pq.push(v);
            break;
        }
        deg[u] = 0;
    }
    return p;
}

vector<pii> prufer(int n, const vector<int> &p) {
    if (n == 1) return {};
    vector<int> deg(n + 1, 1);
    vector<pii> r;
    for (int u : p) deg[u]++;
    priority_queue<int, vector<int>, greater<int>> pq;
    for (int u = 1; u <= n; u++) if (deg[u] == 1) pq.push(u);
    for (int v : p) {
        int u = pq.top();
        pq.pop();
        r.push_back({u, v});
        deg[u] = 0;
        if (--deg[v] == 1) pq.push(v);
    }
    int u = pq.top();
    pq.pop();
    r.push_back({u, pq.top()});
    return r;
}
