auto calc = [](int n) -> Z {
    if (n <= 3) return 1;
    Matrix<Z> a(3, 3), b(3, 1);
    a[1][1] = a[1][3] = a[2][1] = a[3][2] = 1;
    b[1][1] = b[2][1] = b[3][1] = 1;
    auto c = a.pow(n - 3) * b;
    return c[1][1];
};
Z ans = calc(6); // 4
