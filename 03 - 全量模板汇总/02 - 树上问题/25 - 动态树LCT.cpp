struct LCT {
    vector<pii> ch;
    vector<int> fa, val, sum, mx, st;
    vector<bool> tag;

    LCT(int n, int v = 0) : ch(n + 1), fa(n + 1), val(n + 1, v),
        sum(n + 1, v), mx(n + 1, v), tag(n + 1) {
        sum[0] = 0;
    }
    bool top(int x) const {
        return ch[fa[x]][0] != x && ch[fa[x]][1] != x;
    }
    void pull(int x) {
        sum[x] = sum[ch[x][0]] + val[x] + sum[ch[x][1]];
        mx[x] = val[x];
        for (int v : ch[x]) if (v) mx[x] = max(mx[x], mx[v]);
    }
    void rev(int x) {
        if (!x) return;
        swap(ch[x][0], ch[x][1]);
        tag[x] = !tag[x];
    }
    void push(int x) {
        if (!tag[x]) return;
        rev(ch[x][0]);
        rev(ch[x][1]);
        tag[x] = false;
    }
    void rot(int x) {
        int y = fa[x], z = fa[y], k = ch[y][1] == x, w = ch[x][k ^ 1];
        if (!top(y)) ch[z][ch[z][1] == y] = x;
        fa[x] = z;
        ch[x][k ^ 1] = y;
        fa[y] = x;
        ch[y][k] = w;
        if (w) fa[w] = y;
        pull(y);
        pull(x);
    }
    void splay(int x) {
        st = {x};
        for (int u = x; !top(u); u = fa[u]) st.push_back(fa[u]);
        for (int i = st.size(); i--;) push(st[i]);
        while (!top(x)) {
            int y = fa[x], z = fa[y];
            if (!top(y)) rot((ch[y][0] == x) == (ch[z][0] == y) ? y : x);
            rot(x);
        }
        pull(x);
    }
    void access(int x) {
        int y = 0;
        for (int u = x; u; u = fa[u]) {
            splay(u);
            ch[u][1] = y;
            pull(u);
            y = u;
        }
        splay(x);
    }
    void make(int x) {
        access(x);
        rev(x);
    }
    int root(int x) {
        access(x);
        while (ch[x][0]) {
            push(x);
            x = ch[x][0];
        }
        splay(x);
        return x;
    }
    bool same(int u, int v) {
        return u == v || root(u) == root(v);
    }
    bool link(int u, int v) {
        make(u);
        if (root(v) == u) return false;
        fa[u] = v;
        return true;
    }
    bool cut(int u, int v) {
        make(u);
        access(v);
        if (ch[v][0] != u || ch[u][1]) return false;
        ch[v][0] = fa[u] = 0;
        pull(v);
        return true;
    }
    void split(int u, int v) {
        make(u);
        access(v);
    }
    void set(int u, int v) {
        access(u);
        val[u] = v;
        pull(u);
    }
    pii ask(int u, int v) {
        split(u, v);
        return {sum[v], mx[v]};
    }
};
