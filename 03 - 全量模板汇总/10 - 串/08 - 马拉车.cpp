template <bool E = true, bool O = true> struct Manacher {
    int n = 0;
    vector<int> o, e;
    Manacher() = default;
    template <typename A> Manacher(int len, A a) {
        rene(len, a);
    }
    template <typename I> Manacher(I f, I l) {
        reset(f, l);
    }
    template <typename S> Manacher(const S &s) : Manacher(s.begin(), s.end()) {}
    template <typename A> void rene(int len, A a) {
        n = len;
        if constexpr (O) {
            o.clear(), o.reserve(n);
            for (int l = -1, r = -1, i = 0; i != n; i++) {
                int k = i <= r ? min<int>(o[l + r - i], r - i) + 1 : 1;
                while (k <= i && k < n - i && a(i - k) == a(i + k)) k++;
                o.push_back(k - 1);
                if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
            }
        }
        if constexpr (E) {
            e.clear(), e.reserve(n);
            for (int l = 0, r = -1, i = 0; i != n; i++) {
                int k = i <= r ? min<int>(e[l + r - i + 1], r - i + 1) + 1 : 1;
                while (k <= i && k < n - i + 1 && a(i - k) == a(i + k - 1)) k++;
                e.push_back(k - 1);
                if (i + k - 2 > r) l = i - k + 1, r = i + k - 2;
            }
        }
    }
    template <typename I> void reset(I f, I l) {
        rene(l - f, [&](int i) { return *(f + i); });
    }
    int ask(int c) const {
        static_assert(O, "O Must Be True");
        return o[c];
    }
    int ask(int cl, int cr) const {
        static_assert(E, "E Must Be True");
        return e[cr];
    }
    int max() const {
        auto a = find();
        return a[1] - a[0];
    }
    array<int, 2> find() const {
        array<int, 2> a{0, 0};
        if constexpr (O) {
            for (int i = 0; i < n; ++i) {
                array<int, 2> b{i - o[i], i + o[i] + 1};
                if (b[1] - b[0] > a[1] - a[0]) a = b;
            }
        }
        if constexpr (E) {
            for (int i = 0; i < n; ++i) {
                array<int, 2> b{i - e[i], i + e[i]};
                if (b[1] - b[0] > a[1] - a[0]) a = b;
            }
        }
        return a;
    }
    bool check(int l, int r) const {
        if ((l ^ r) & 1)
            return e[(l + r + 1) >> 1] > (r - l) >> 1;
        else
            return o[(l + r) >> 1] >= (r - l) >> 1;
    }
};
