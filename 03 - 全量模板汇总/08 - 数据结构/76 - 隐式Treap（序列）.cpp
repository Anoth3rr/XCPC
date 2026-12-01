struct FHQ {
    struct node {
        int l = 0, r = 0, siz = 0, pri = 0;
        int v = 0, sum = 0, tag = 0;
        bool rev = false;
    };
    int rt = 0;
    vector<node> t = {{}};
    mt19937 rng{random_device{}()};
    FHQ() {}
    FHQ(const vector<int> &a) {
        for (int i = 1; i < a.size(); ++i) insert(i, a[i]);
    }
    int size() const { return t[rt].siz; }
    void pull(int p) {
        t[p].siz = t[t[p].l].siz + t[t[p].r].siz + 1;
        t[p].sum = t[t[p].l].sum + t[t[p].r].sum + t[p].v;
    }
    void add(int p, int v) {
        if (!p) return;
        t[p].v += v, t[p].sum += t[p].siz * v, t[p].tag += v;
    }
    void flip(int p) {
        if (!p) return;
        swap(t[p].l, t[p].r);
        t[p].rev ^= 1;
    }
    void push(int p) {
        if (t[p].tag) {
            add(t[p].l, t[p].tag), add(t[p].r, t[p].tag);
            t[p].tag = 0;
        }
        if (t[p].rev) {
            flip(t[p].l), flip(t[p].r);
            t[p].rev = false;
        }
    }
    void split(int p, int k, int &x, int &y) {
        if (!p) return x = y = 0, void();
        push(p);
        if (t[t[p].l].siz < k) {
            x = p;
            split(t[p].r, k - t[t[p].l].siz - 1, t[p].r, y);
        } else {
            y = p;
            split(t[p].l, k, x, t[p].l);
        }
        pull(p);
    }
    int merge(int x, int y) {
        if (!x || !y) return x | y;
        if (t[x].pri < t[y].pri) {
            push(x);
            t[x].r = merge(t[x].r, y);
            pull(x);
            return x;
        }
        push(y);
        t[y].l = merge(x, t[y].l);
        pull(y);
        return y;
    }
    void insert(int p, int v) {
        int x, y, k = t.size(), pri = rng();
        split(rt, p - 1, x, y);
        t.push_back({0, 0, 1, pri, v, v, 0, false});
        rt = merge(merge(x, k), y);
    }
    void erase(int l, int r) {
        int x, y, z;
        split(rt, r, y, z), split(y, l - 1, x, y);
        rt = merge(x, z);
    }
    void update(int l, int r, int v) {
        int x, y, z;
        split(rt, r, y, z), split(y, l - 1, x, y);
        add(y, v);
        rt = merge(merge(x, y), z);
    }
    void reverse(int l, int r) {
        int x, y, z;
        split(rt, r, y, z), split(y, l - 1, x, y);
        flip(y);
        rt = merge(merge(x, y), z);
    }
    int ask(int l, int r) {
        int x, y, z;
        split(rt, r, y, z), split(y, l - 1, x, y);
        int ans = t[y].sum;
        rt = merge(merge(x, y), z);
        return ans;
    }
};
