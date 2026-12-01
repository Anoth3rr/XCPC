template <class T, class F, class G> struct Rerooting {
    int n, m = 0;
    T id;
    F merge;
    G trans;
    vector<vector<pii>> g;
    vector<int> fa, ord;
    vector<T> bas, dn, up, ans;

    Rerooting(int n, T id, F merge, G trans)
        : n(n), id(id), merge(merge), trans(trans), g(n + 1), fa(n + 1),
          bas(n + 1, id), dn(n + 1, id), up(n + 1, id), ans(n + 1, id) {}

    int add(int u, int v) {
        int eid = m++;
        g[u].push_back({v, eid});
        g[v].push_back({u, eid});
        return eid;
    }
    void work(int root = 1) {
        fill(fa.begin(), fa.end(), 0);
        ord = {root};
        for (int i = 0; i < ord.size(); i++) {
            int u = ord[i];
            for (auto [v, eid] : g[u]) {
                if (v == fa[u]) continue;
                fa[v] = u;
                ord.push_back(v);
            }
        }

        for (int i = n - 1; i >= 0; i--) {
            int u = ord[i];
            dn[u] = bas[u];
            for (auto [v, eid] : g[u]) {
                if (v != fa[u]) dn[u] = merge(dn[u], trans(dn[v], v, u, eid));
            }
        }

        fill(up.begin(), up.end(), id);
        for (int u : ord) {
            int deg = g[u].size();
            vector<T> val(deg, id), pre(deg + 1, id), suf(deg + 1, id);
            for (int i = 0; i < deg; i++) {
                auto [v, eid] = g[u][i];
                val[i] = v == fa[u] ? up[u] : trans(dn[v], v, u, eid);
                pre[i + 1] = merge(pre[i], val[i]);
            }
            for (int i = deg - 1; i >= 0; i--) suf[i] = merge(val[i], suf[i + 1]);
            ans[u] = merge(bas[u], pre[deg]);
            for (int i = 0; i < deg; i++) {
                auto [v, eid] = g[u][i];
                if (v == fa[u]) continue;
                T a = merge(bas[u], merge(pre[i], suf[i + 1]));
                up[v] = trans(a, u, v, eid);
            }
        }
    }
};
