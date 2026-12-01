template<class F> int wqs(int l, int r, int k, F f) {
    while (l < r) {
        int m = l + (r - l + 1) / 2;
        if (f(m)[1] >= k) l = m;
        else r = m - 1;
    }
    return f(l)[0] - l * k;
}
