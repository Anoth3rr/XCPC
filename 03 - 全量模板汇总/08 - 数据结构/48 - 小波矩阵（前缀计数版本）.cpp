struct WaveletMatrix {
    int lg;
    vector<int> val;
    vector<int> mid;
    vector<vector<int>> z; // 每层的 0 前缀和

    WaveletMatrix(const vector<int> &a) {
        int n = a.size() - 1;
        val.assign(a.begin() + 1, a.end());
        sort(val.begin(), val.end());
        val.erase(unique(val.begin(), val.end()), val.end());

        int m = val.size();
        lg = m <= 1 ? 1 : __lg(m - 1) + 1;

        vector<int> cur(n + 1), nxt(n + 1);
        for (int i = 1; i <= n; ++i) {
            cur[i] = lower_bound(val.begin(), val.end(), a[i]) - val.begin();
        }

        mid.resize(lg);
        z.assign(lg, vector<int>(n + 1));
        for (int d = 0; d < lg; ++d) {
            int pos = lg - 1 - d;
            for (int i = 1; i <= n; ++i) {
                z[d][i] = z[d][i - 1] + ((cur[i] >> pos & 1) == 0);
            }

            mid[d] = z[d][n];
            int p0 = 0, p1 = mid[d];
            for (int i = 1; i <= n; ++i) {
                if (cur[i] >> pos & 1) nxt[++p1] = cur[i];
                else nxt[++p0] = cur[i];
            }
            cur.swap(nxt);
        }
    }

    int kth(int L, int R, int k) const {
        int ans = 0;
        for (int d = 0; d < lg; ++d) {
            int zL = z[d][L - 1], zR = z[d][R];
            if (k <= zR - zL) {
                L = zL + 1, R = zR;
            } else {
                k -= zR - zL, ans |= 1LL << (lg - 1 - d);
                L = mid[d] + L - zL, R = mid[d] + R - zR;
            }
        }
        return val[ans];
    }

    int kthLarge(int L, int R, int k) const {
        return kth(L, R, R - L + 2 - k);
    }

    int lessRank(int l, int r, int k) const { // 小于离散化编号 k 的个数
        if (l > r || k <= 0) return 0;
        if (k >= val.size()) return r - l + 1;
        int ans = 0;
        for (int d = 0; d < lg; ++d) {
            int x = z[d][l - 1], y = z[d][r];
            if (k >> (lg - 1 - d) & 1) {
                ans += y - x;
                l = mid[d] + l - x, r = mid[d] + r - y;
            } else {
                l = x + 1, r = y;
            }
        }
        return ans;
    }
    int countLess(int l, int r, int x) const {
        int k = lower_bound(val.begin(), val.end(), x) - val.begin();
        return lessRank(l, r, k);
    }
    int countLE(int l, int r, int x) const {
        int k = upper_bound(val.begin(), val.end(), x) - val.begin();
        return lessRank(l, r, k);
    }
    int count(int l, int r, int x, int y) const {
        if (x > y) return 0;
        return countLE(l, r, y) - countLess(l, r, x);
    }
    int freq(int l, int r, int x) const {
        return countLE(l, r, x) - countLess(l, r, x);
    }
};
