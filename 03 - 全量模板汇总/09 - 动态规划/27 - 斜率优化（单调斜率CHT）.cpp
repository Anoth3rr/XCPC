struct CHT {
    struct Line {
        int k, b;
        i128 at(int x) const { return i128(k) * x + b; }
    };
    vector<Line> q;
    int p = 0;

    void add(int k, int b) {
        Line f{k, b};
        if (!q.empty() && q.back().k == k) {
            if (q.back().b <= b) return;
            q.pop_back();
        }
        auto bad = [&](const Line &a, const Line &b, const Line &c) {
            return (i128(b.b) - a.b) * (i128(b.k) - c.k)
                >= (i128(c.b) - b.b) * (i128(a.k) - b.k);
        };
        while (q.size() >= 2 && bad(q[q.size() - 2], q.back(), f)) q.pop_back();
        q.push_back(f);
        int n = q.size();
        p = min(p, n - 1);
    }
    int ask(int x) const {
        int n = q.size(), l = 0, r = n - 1;
        while (l < r) {
            int m = (l + r) / 2;
            if (q[m].at(x) <= q[m + 1].at(x)) r = m;
            else l = m + 1;
        }
        return q[l].at(x);
    }
    int askMono(int x) {
        int n = q.size();
        while (p + 1 < n && q[p + 1].at(x) <= q[p].at(x)) p++;
        return q[p].at(x);
    }
};
