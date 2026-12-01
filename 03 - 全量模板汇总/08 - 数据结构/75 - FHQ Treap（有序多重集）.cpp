struct FHQ {
    struct node {
        int l = 0, r = 0, siz = 0, cnt = 0, v = 0, pri = 0;
    };
    vector<node> t = {{}};
    int rt = 0;
    mt19937 rng{random_device{}()};

    void pull(int p) {
        t[p].siz = t[t[p].l].siz + t[t[p].r].siz + t[p].cnt;
    }
    void split(int p, int v, int &x, int &y, bool eq = false) {
        if (!p) return x = y = 0, void();
        if (t[p].v < v || (eq && t[p].v == v)) {
            x = p;
            split(t[p].r, v, t[p].r, y, eq);
        } else {
            y = p;
            split(t[p].l, v, x, t[p].l, eq);
        }
        pull(p);
    }
    int merge(int x, int y) {
        if (!x || !y) return x | y;
        if (t[x].pri < t[y].pri) {
            t[x].r = merge(t[x].r, y);
            pull(x);
            return x;
        }
        t[y].l = merge(x, t[y].l);
        pull(y);
        return y;
    }
    void insert(int v, int c = 1) {
        int x, y, z;
        split(rt, v, x, y);
        split(y, v, y, z, true);
        if (y) t[y].cnt += c, pull(y);
        else {
            y = t.size();
            int pri = rng();
            t.push_back({0, 0, c, c, v, pri});
        }
        rt = merge(merge(x, y), z);
    }
    void erase(int v, int c = 1) {
        int x, y, z;
        split(rt, v, x, y);
        split(y, v, y, z, true);
        if (y) {
            if (t[y].cnt > c) t[y].cnt -= c, pull(y);
            else y = 0;
        }
        rt = merge(merge(x, y), z);
    }
    int size() const { return t[rt].siz; }
    int count(int v) const {
        int p = rt;
        while (p && t[p].v != v) p = v < t[p].v ? t[p].l : t[p].r;
        return t[p].cnt;
    }
    int rank(int v) const {
        int p = rt, ans = 1;
        while (p) {
            if (t[p].v >= v) p = t[p].l;
            else ans += t[t[p].l].siz + t[p].cnt, p = t[p].r;
        }
        return ans;
    }
    optional<int> kth(int k) const {
        if (k < 1 || k > size()) return nullopt;
        int p = rt;
        while (p) {
            int s = t[t[p].l].siz;
            if (k <= s) p = t[p].l;
            else if (k <= s + t[p].cnt) return t[p].v;
            else k -= s + t[p].cnt, p = t[p].r;
        }
        return nullopt;
    }
    optional<int> prec(int v) const { return kth(rank(v) - 1); }
    optional<int> sufc(int v) const { return kth(rank(v) + count(v)); }
};
