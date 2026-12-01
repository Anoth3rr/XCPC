template<class T, class Cmp = less<T>> struct Heap {
    struct node {
        T v{};
        int l = 0, r = 0, dis = 0;
    };
    vector<node> t = {{}};
    vector<int> rt, siz;
    Heap(int n) : rt(n + 1), siz(n + 1) {}

    int join(int x, int y) {
        if (!x || !y) return x | y;
        if (Cmp{}(t[x].v, t[y].v)) swap(x, y);
        t[x].r = join(t[x].r, y);
        if (t[t[x].l].dis < t[t[x].r].dis) swap(t[x].l, t[x].r);
        t[x].dis = t[t[x].r].dis + 1;
        return x;
    }
    void merge(int x, int y) {
        if (x == y) return;
        rt[x] = join(rt[x], rt[y]);
        siz[x] += siz[y];
        rt[y] = siz[y] = 0;
    }
    void push(int x, T v) {
        t.push_back({v, 0, 0, 1});
        rt[x] = join(rt[x], t.size() - 1);
        ++siz[x];
    }
    T ask(int x) const { return t[rt[x]].v; }
    T pop(int x) {
        int p = rt[x];
        rt[x] = join(t[p].l, t[p].r);
        --siz[x];
        return t[p].v;
    }
    void clear(int x) { rt[x] = siz[x] = 0; }
};
