struct Bitset {
    int n = 0;
    vector<u64> a;
    Bitset(int n = 0, bool v = false) { resize(n, v); }
    void trim() {
        if (n % 64) a.back() &= (1ULL << (n % 64)) - 1;
    }
    void resize(int m, bool v = false) {
        a.resize((m + 63) / 64, v ? ~0ULL : 0);
        if (v && m > n && n % 64) a[n / 64] |= ~0ULL << (n % 64);
        n = m;
        trim();
    }
    bool test(int p) const { return a[p / 64] >> (p % 64) & 1; }
    void set(int p, bool v = true) {
        u64 bit = 1ULL << (p % 64);
        if (v) a[p / 64] |= bit;
        else a[p / 64] &= ~bit;
    }
    void set() { fill(a.begin(), a.end(), ~0ULL); trim(); }
    void reset() { fill(a.begin(), a.end(), 0); }
    void flip(int p) { a[p / 64] ^= 1ULL << (p % 64); }
    void flip() {
        for (auto &x : a) x = ~x;
        trim();
    }
    int count() const {
        int ans = 0;
        for (u64 x : a) ans += __builtin_popcountll(x);
        return ans;
    }
    bool any() const {
        for (u64 x : a) if (x) return true;
        return false;
    }
    bool all() const { return count() == n; }
    Bitset &operator&=(const Bitset &b) {
        for (int i = 0; i < a.size(); ++i) a[i] &= b.a[i];
        return *this;
    }
    Bitset &operator|=(const Bitset &b) {
        for (int i = 0; i < a.size(); ++i) a[i] |= b.a[i];
        return *this;
    }
    Bitset &operator^=(const Bitset &b) {
        for (int i = 0; i < a.size(); ++i) a[i] ^= b.a[i];
        return *this;
    }
    Bitset &operator<<=(int s) {
        if (s >= n) return reset(), *this;
        int w = s / 64, b = s % 64, m = a.size();
        for (int i = m - 1; i >= 0; --i) {
            u64 x = i >= w ? a[i - w] << b : 0;
            if (b && i > w) x |= a[i - w - 1] >> (64 - b);
            a[i] = x;
        }
        trim();
        return *this;
    }
    Bitset &operator>>=(int s) {
        if (s >= n) return reset(), *this;
        int w = s / 64, b = s % 64, m = a.size();
        for (int i = 0; i < m; ++i) {
            u64 x = i + w < m ? a[i + w] >> b : 0;
            if (b && i + w + 1 < m) x |= a[i + w + 1] << (64 - b);
            a[i] = x;
        }
        return *this;
    }
    friend Bitset operator&(Bitset a, const Bitset &b) { return a &= b; }
    friend Bitset operator|(Bitset a, const Bitset &b) { return a |= b; }
    friend Bitset operator^(Bitset a, const Bitset &b) { return a ^= b; }
    friend Bitset operator<<(Bitset a, int s) { return a <<= s; }
    friend Bitset operator>>(Bitset a, int s) { return a >>= s; }
    Bitset operator~() const {
        Bitset b = *this;
        b.flip();
        return b;
    }
    int next(int p = 0) const {
        p = max(p, 0LL);
        if (p >= n) return n;
        int k = p / 64;
        u64 x = a[k] & (~0ULL << (p % 64));
        while (!x && ++k < a.size()) x = a[k];
        return x ? k * 64 + __builtin_ctzll(x) : n;
    }
    int prev(int p) const {
        p = min(p, n - 1);
        if (p < 0) return n;
        int k = p / 64;
        u64 x = a[k] & (~0ULL >> (63 - p % 64));
        while (!x && --k >= 0) x = a[k];
        return x ? k * 64 + 63 - __builtin_clzll(x) : n;
    }
    template<class F> void each(F f) const {
        for (int i = 0; i < a.size(); ++i) {
            for (u64 x = a[i]; x; x &= x - 1) {
                f(i * 64 + __builtin_ctzll(x));
            }
        }
    }
};
