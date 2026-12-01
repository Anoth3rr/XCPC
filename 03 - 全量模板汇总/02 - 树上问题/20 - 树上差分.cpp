struct TreeDiff {
    const Tree &tr;
    vector<int> tv, te;

    TreeDiff(const Tree &tr) : tr(tr), tv(tr.n + 1), te(tr.n + 1) {}
    void clear() {
        fill(tv.begin(), tv.end(), 0);
        fill(te.begin(), te.end(), 0);
    }
    void addV(int u, int v, int w) {
        int p = tr.lca(u, v);
        tv[u] += w;
        tv[v] += w;
        tv[p] -= w;
        if (tr.fa[p]) tv[tr.fa[p]] -= w;
    }
    void addE(int u, int v, int w) {
        int p = tr.lca(u, v);
        te[u] += w;
        te[v] += w;
        te[p] -= w;
        te[p] -= w;
    }
    vector<int> collect(vector<int> a) const {
        for (int i = tr.n; i >= 1; i--) {
            int u = tr.rev[i];
            if (tr.fa[u]) a[tr.fa[u]] += a[u];
        }
        return a;
    }
    vector<int> askV() const { return collect(tv); }
    vector<int> askE() const { return collect(te); }
};
