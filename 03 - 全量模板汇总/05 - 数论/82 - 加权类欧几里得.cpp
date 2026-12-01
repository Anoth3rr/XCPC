struct Euclid {
    struct Ans {
        Z s, t, u;
    };

    static Z sum1(int n) {
        return Z(n) * (Z(n) + 1) / Z(2);
    }

    static Z sum2(int n) {
        return Z(n) * (Z(n) + 1) * (Z(n) * 2 + 1) / Z(6);
    }

    static Ans ask(int a, int b, int c, int n) {
        assert(a >= 0 && b >= 0 && c > 0 && n >= 0);
        assert(Z(2) != Z(0) && Z(6) != Z(0));
        if (a >= c || b >= c) {
            int q = a / c, p = b / c;
            Ans x = ask(a % c, b % c, c, n);
            Z m = Z(n) + 1, s = sum1(n), t = sum2(n);
            Z qz = q, pz = p;
            return {
                qz * s + pz * m + x.s,
                qz * t + pz * s + x.t,
                qz * qz * t + pz * pz * m + Z(2) * qz * pz * s + Z(2) * qz * x.t + Z(2) * pz * x.s + x.u,
            };
        }
        if (!a) return {};
        int m = (i128(a) * n + b) / c;
        if (!m) return {};
        Ans x = ask(c, c - b - 1, a, m - 1);
        Z mz = m, nz = n;
        return {
            nz * mz - x.s,
            mz * sum1(n) - (x.u + x.s) / Z(2),
            nz * mz * mz - Z(2) * x.t - x.s,
        };
    }
};
