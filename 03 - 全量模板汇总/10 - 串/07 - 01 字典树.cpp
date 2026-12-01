struct Trie {
    struct Node {
        array<int, 2> to{};
        int ps = 0, ed = 0;
    };
    vector<Node> tr;
    Trie() {
        clear();
    }
    void clear() {
        tr.assign(1, Node());
    }
    bool empty() const {
        return tr[0].ps == 0;
    }
    void insert(int x) {
        int u = 0;
        ++tr[u].ps;
        for (int b = 31; b >= 0; --b) {
            int v = (x >> b) & 1;
            if (!tr[u].to[v]) {
                tr[u].to[v] = (int)tr.size();
                tr.emplace_back();
            }
            u = tr[u].to[v];
            ++tr[u].ps;
        }
        ++tr[u].ed;
    }

    bool erase(int x) {
        int u = 0;
        vector<int> path{0};
        for (int b = 31; b >= 0; --b) {
            int v = (x >> b) & 1;
            if (!tr[u].to[v]) return false;
            u = tr[u].to[v];
            path.push_back(u);
        }
        if (!tr[u].ed) return false;
        --tr[u].ed;
        for (int p : path) --tr[p].ps;
        return true;
    }

    int ask(int x) const {
        int u = 0;
        for (int b = 31; b >= 0; --b) {
            int v = (x >> b) & 1;

            if (!tr[u].to[v]) return 0;
            u = tr[u].to[v];
        }
        return tr[u].ed;
    }

    int pre(int x, int len) const {
        if (len < 0 || len > 32) return 0;
        int u = 0;
        for (int b = 31; b >= 32 - len; --b) {
            int v = (x >> b) & 1;
            if (!tr[u].to[v]) return 0;
            u = tr[u].to[v];
            if (!tr[u].ps) return 0;
        }
        return tr[u].ps;
    }

    int max(int x) const {
        if (empty()) return 0;
        int u = 0, ans = 0;
        for (int b = 31; b >= 0; --b) {
            int bit = (x >> b) & 1;
            int want = bit ^ 1;
            int v = tr[u].to[want];

            if (v && tr[v].ps) {
                ans |= 1ULL << b;
                u = v;
            } else {
                u = tr[u].to[bit];
            }
        }
        return ans;
    }

    int min(int x) const {
        if (empty()) return 0;
        int u = 0, ans = 0;
        for (int b = 31; b >= 0; --b) {
            int bit = (x >> b) & 1;
            int v = tr[u].to[bit];
            if (v && tr[v].ps) {
                u = v;
            } else {
                ans |= 1ULL << b;
                u = tr[u].to[bit ^ 1];
            }
        }
        return ans;
    }
};
