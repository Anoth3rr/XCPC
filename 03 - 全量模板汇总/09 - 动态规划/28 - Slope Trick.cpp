struct Slope {
    static constexpr int inf = 1LL << 60;
    priority_queue<int> l;
    priority_queue<int, vector<int>, greater<int>> r;
    int dl = 0, dr = 0, mn = 0;
    void left(int a) { // 加 max(a-x,0)
        if (r.size() && r.top() + dr < a) {
            int x = r.top() + dr;
            r.pop();
            mn += a - x;
            r.push(a - dr);
            l.push(x - dl);
        } else l.push(a - dl);
    }
    void right(int a) { // 加 max(x-a,0)
        if (l.size() && l.top() + dl > a) {
            int x = l.top() + dl;
            l.pop();
            mn += x - a;
            l.push(a - dl);
            r.push(x - dr);
        } else r.push(a - dr);
    }
    void add(int a) { left(a); right(a); } // 加 |x-a|
    void pre() { r = {}; } // f(x) = min{f(y): y<=x}
    void suf() { l = {}; } // f(x) = min{f(y): y>=x}
    void shift(int a, int b) { dl += a; dr += b; } // min{f(y): x-b<=y<=x-a}，a<=b
    void shift(int a) { shift(a, a); }
    pii range() const {
        return {l.size() ? l.top() + dl : -inf, r.size() ? r.top() + dr : inf};
    }
    int ask(int x) const {
        int v = mn;
        auto a = l;
        auto b = r;
        while (a.size()) {
            v += max(0LL, a.top() + dl - x);
            a.pop();
        }
        while (b.size()) {
            v += max(0LL, x - b.top() - dr);
            b.pop();
        }
        return v;
    }
};
