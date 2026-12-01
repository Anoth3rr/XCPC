struct HLD {
    struct node {
        int l, r, sum, lazy;
    };
    int n, idx = 0;
    vector<vector<int>> g;
    vector<int> fa, dep, siz, son, top, id;
    vector<node> t;

    HLD(int n) : n(n), g(n + 1), fa(n + 1), dep(n + 1), siz(n + 1),
                 son(n + 1), top(n + 1), id(n + 1), t(4 * n + 5) {}

    void add(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }

    void work(const vector<int> &a, int root = 1) {
        idx = 0;
        vector<int> b(n + 1);
        auto dfs1 = [&](auto &&self, int u, int p) -> void {
            fa[u] = p;
            dep[u] = dep[p] + 1;
            siz[u] = 1;
            son[u] = 0;
            for (int v : g[u]) {
                if (v == p) continue;
                self(self, v, u);
                siz[u] += siz[v];
                if (siz[v] > siz[son[u]]) son[u] = v;
            }
        };
        auto dfs2 = [&](auto &&self, int u, int up) -> void {
            top[u] = up;
            id[u] = ++idx;
            b[idx] = a[u];
            if (son[u]) self(self, son[u], up);
            for (int v : g[u]) {
                if (v == fa[u] || v == son[u]) continue;
                self(self, v, v);
            }
        };
        auto build = [&](auto &&self, int p, int l, int r) -> void {
            t[p] = {l, r, 0, 0};
            if (l == r) return t[p].sum = b[l], void();
            int m = (l + r) >> 1;
            self(self, p << 1, l, m);
            self(self, p << 1 | 1, m + 1, r);
            pull(p);
        };
        dfs1(dfs1, root, 0);
        dfs2(dfs2, root, root);
        build(build, 1, 1, n);
    }

    void work(int root = 1) { work(vector<int>(n + 1), root); }

    void pull(int p) { t[p].sum = t[p << 1].sum + t[p << 1 | 1].sum; }

    void apply(int p, int x) {
        t[p].sum += (t[p].r - t[p].l + 1) * x;
        t[p].lazy += x;
    }

    void push(int p) {
        if (!t[p].lazy) return;
        apply(p << 1, t[p].lazy);
        apply(p << 1 | 1, t[p].lazy);
        t[p].lazy = 0;
    }

    void update(int l, int r, int x, int p = 1) {
        if (l <= t[p].l && t[p].r <= r) return apply(p, x);
        push(p);
        int m = (t[p].l + t[p].r) >> 1;
        if (l <= m) update(l, r, x, p << 1);
        if (r > m) update(l, r, x, p << 1 | 1);
        pull(p);
    }

    int query(int l, int r, int p = 1) {
        if (l <= t[p].l && t[p].r <= r) return t[p].sum;
        push(p);
        int m = (t[p].l + t[p].r) >> 1, ans = 0;
        if (l <= m) ans += query(l, r, p << 1);
        if (r > m) ans += query(l, r, p << 1 | 1);
        return ans;
    }

    void modify(int u, int v, int x) { // 路径加
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            update(id[top[u]], id[u], x);
            u = fa[top[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        update(id[u], id[v], x);
    }

    int ask(int u, int v) { // 路径和
        int ans = 0;
        while (top[u] != top[v]) {
            if (dep[top[u]] < dep[top[v]]) swap(u, v);
            ans += query(id[top[u]], id[u]);
            u = fa[top[u]];
        }
        if (dep[u] > dep[v]) swap(u, v);
        return ans + query(id[u], id[v]);
    }

    void modify(int u, int x) { update(id[u], id[u] + siz[u] - 1, x); }
    int ask(int u) { return query(id[u], id[u] + siz[u] - 1); }
};

HLD tr(n);
// tr.add(u, v); 添加树边
tr.work(a, root);       // a 为点权；tr.work(root) 则全部初始化为 0

tr.modify(u, v, x);     // u 到 v 的路径加 x
tr.ask(u, v);           // 路径和
tr.modify(u, x);        // u 的子树加 x
tr.ask(u);              // 子树和
