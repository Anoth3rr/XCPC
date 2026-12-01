int fib[100] = {1, 2};
map<int, bool> mp;
void init() {
  for (int i = 2; i <= 86; ++ i) fib[i] = fib[i - 1] + fib[i - 2];
    for (int i = 0; i <= 86; ++ i) mp[fib[i]] = 1;
}
void solve() {
    int n; cin >> n;
    if (mp[n] == 1) cout << "lose" << endl;
    else cout << "win" << endl;
}
