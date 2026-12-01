vector<int> cdq(vector<array<int, 3>> p) {
    int n = p.size();
    vector<int> ans(n), z;
    if (!n) return ans;
    sort(p.begin(), p.end());
    for (auto x : p) z.push_back(x[2]);
    sort(z.begin(), z.end());
    z.erase(unique(z.begin(), z.end()), z.end());

    struct P { int y, z, cnt, sum; };
    vector<P> a;
    for (int i = 0; i < n;) {
        int j = i + 1;
        while (j < n && p[j] == p[i]) j++;
        int k = lower_bound(z.begin(), z.end(), p[i][2]) - z.begin() + 1;
        a.push_back({p[i][1], k, j - i, 0});
        i = j;
    }
    int siz = a.size();
    vector<P> t(siz);
    BIT tr(z.size());
    auto dfs = [&](auto &&self, int l, int r) -> void {
        if (l >= r) return;
        int m = (l + r) / 2;
        self(self, l, m);
        self(self, m + 1, r);
        int i = l, j = m + 1, k = l;
        while (i <= m && j <= r) {
            if (a[i].y <= a[j].y) {
                tr.add(a[i].z, a[i].cnt);
                t[k++] = a[i++];
            } else {
                a[j].sum += tr.ask(1, a[j].z);
                t[k++] = a[j++];
            }
        }
        int stop = i;
        while (j <= r) {
            a[j].sum += tr.ask(1, a[j].z);
            t[k++] = a[j++];
        }
        while (i <= m) t[k++] = a[i++];
        for (int x = l; x < stop; x++) tr.add(a[x].z, -a[x].cnt);
        copy(t.begin() + l, t.begin() + r + 1, a.begin() + l);
    };
    dfs(dfs, 0, siz - 1);
    for (auto x : a) ans[x.sum + x.cnt - 1] += x.cnt;
    return ans;
}
