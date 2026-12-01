struct DLX {
    vector<int> l, r, u, d, row, col, s, cur, ans;

    DLX(int m) : l(m + 1), r(l), u(l), d(l), row(l), col(l), s(l) {
        for (int i = 0; i <= m; i++) {
            l[i] = i - 1, r[i] = i + 1;
            u[i] = d[i] = col[i] = i;
        }
        l[0] = m, r[m] = 0;
    }

    void add(int id, const vector<int> &a) {
        int h = 0;
        for (int c : a) {
            assert(1 <= c && c < s.size());
            int x = l.size();
            l.push_back(x), r.push_back(x);
            u.push_back(u[c]), d.push_back(c);
            row.push_back(id), col.push_back(c);
            d[u[c]] = x, u[c] = x, s[c]++;
            if (!h) h = x;
            else {
                l[x] = l[h], r[x] = h;
                r[l[h]] = x, l[h] = x;
            }
        }
    }

    void del(int c) {
        r[l[c]] = r[c], l[r[c]] = l[c];
        for (int i = d[c]; i != c; i = d[i]) {
            for (int j = r[i]; j != i; j = r[j]) {
                d[u[j]] = d[j], u[d[j]] = u[j];
                s[col[j]]--;
            }
        }
    }

    void undo(int c) {
        for (int i = u[c]; i != c; i = u[i]) {
            for (int j = l[i]; j != i; j = l[j]) {
                s[col[j]]++;
                d[u[j]] = j, u[d[j]] = j;
            }
        }
        r[l[c]] = c, l[r[c]] = c;
    }

    bool dfs() {
        if (!r[0]) {
            ans = cur;
            return true;
        }
        int c = r[0];
        for (int j = r[c]; j; j = r[j]) if (s[j] < s[c]) c = j;
        if (!s[c]) return false;
        del(c);
        for (int i = d[c]; i != c; i = d[i]) {
            cur.push_back(row[i]);
            for (int j = r[i]; j != i; j = r[j]) del(col[j]);
            bool ok = dfs();
            for (int j = l[i]; j != i; j = l[j]) undo(col[j]);
            cur.pop_back();
            if (ok) {
                undo(c);
                return true;
            }
        }
        undo(c);
        return false;
    }

    bool work() {
        cur.clear(), ans.clear();
        return dfs();
    }
};
