template<bool Min = true, class T> int booth(const T &s) {
    int n = s.size();
    if (!n) return 0;
    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        auto x = s[(i + k) % n], y = s[(j + k) % n];
        if (x == y) {
            k++;
            continue;
        }
        if ((x > y) == Min) i += k + 1;
        else j += k + 1;
        if (i == j) j++;
        k = 0;
    }
    return min(i, j);
}
