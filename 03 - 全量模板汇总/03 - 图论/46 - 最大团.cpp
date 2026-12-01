struct Clique {
    int n;
    vector<u64> g;
    vector<int> now, ans;

    Clique(int n) : n(n), g(n) {}
    void add(int u, int v) {
        u--, v--;
        g[u] |= u64{1} << v;
        g[v] |= u64{1} << u;
    }

    vector<int> work() {
        now.clear(), ans.clear();
        dfs(n == 64 ? ~u64{} : (u64{1} << n) - 1);
        return ans;
    }

    void color(u64 p, vector<int>& v, vector<int>& c) {
        for (int k = 1; p; ++k) {
            u64 q = p;
            while (q) {
                int x = __builtin_ctzll(q);
                u64 b = u64{1} << x;
                v.push_back(x), c.push_back(k);
                p ^= b, q ^= b, q &= ~g[x];
            }
        }
    }

    void dfs(u64 p) {
        if (!p) {
            if (now.size() > ans.size()) ans = now;
            return;
        }
        vector<int> v, c;
        color(p, v, c);
        for (int i = v.size(); i--;) {
            if (now.size() + c[i] <= ans.size()) return;
            int x = v[i];
            now.push_back(x + 1), dfs(p & g[x]), now.pop_back();
            p &= ~(u64{1} << x);
        }
    }
};
