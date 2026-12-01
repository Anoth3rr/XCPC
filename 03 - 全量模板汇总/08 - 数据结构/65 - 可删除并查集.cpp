struct DSU {
    vector<int> f, id, siz, rk;
    DSU(int n) : f(n + 1), id(n + 1), siz(n + 1, 1), rk(n + 1) {
        iota(f.begin(), f.end(), 0);
        iota(id.begin(), id.end(), 0);
    }
    int find(int x) {
        while (x != f[x]) x = f[x] = f[f[x]];
        return x;
    }
    bool merge(int x, int y) {
        x = find(id[x]), y = find(id[y]);
        if (x == y) return false;
        if (rk[x] < rk[y]) swap(x, y);
        f[y] = x, siz[x] += siz[y];
        if (rk[x] == rk[y]) ++rk[x];
        return true;
    }
    void erase(int x) {
        int p = find(id[x]);
        if (siz[p] == 1) return;
        --siz[p];
        id[x] = f.size();
        f.push_back(id[x]);
        siz.push_back(1), rk.push_back(0);
    }
    bool same(int x, int y) {
        return find(id[x]) == find(id[y]);
    }
    int size(int x) {
        return siz[find(id[x])];
    }
};
