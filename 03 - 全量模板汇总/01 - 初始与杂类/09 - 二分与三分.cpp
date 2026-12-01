// 整数域二分：check(x) 随 x 增大从 false 变为 true，且存在 true，返回首个 true 的位置
int ans = r;
// assert(check(ans));
while (l <= r) {
    int m = l + (r - l) / 2;
    if (check(m)) ans = m, r = m - 1;
    else l = m + 1;
}
return ans;

// 整数域二分：check(x) 随 x 增大从 true 变为 false，且存在 true，返回最后一个 true 的位置
int ans = l;
// assert(check(ans));
while (l <= r) {
    int m = l + (r - l) / 2;
    if (check(m)) ans = m, l = m + 1;
    else r = m - 1;
}
return ans;

// 实数域二分：限制二分次数，check(l) = false、check(r) = true，返回首个 true 的位置
for (int i = 1; i <= 100; ++i) {
    ld m = l + (r - l) / 2;
    if (check(m)) r = m;
    else l = m;
}
return r;

// 整数域三分：单谷函数返回最小值所在位置，单峰应改变比较方向，多个最小值返回平台最左侧位置
while (l < r) {
    int m = l + (r - l) / 2;
    if (check(m) <= check(m + 1)) r = m;
    else l = m + 1;
}
return l;

// 实数域三分：单谷函数返回最小值所在近似位置，单峰应改变比较方向
// 处理不了形如“平台-谷-平台”的函数，如 min((x - 1) ^ 2, 1)
for (int i = 1; i <= 100; ++i) {
    ld m1 = l + (r - l) / 3;
    ld m2 = l + (r - l) * 2 / 3;
    if (check(m1) < check(m2)) r = m2;
    else l = m1;
}
return l;