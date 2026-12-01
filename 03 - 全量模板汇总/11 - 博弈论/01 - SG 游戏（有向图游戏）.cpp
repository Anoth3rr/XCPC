int m, n;
vector<int> step, memo, seen;
int stamp = 0;

int sg(int x) {
    if (memo[x] != -1) return memo[x];
    int tag = ++stamp;
    for (int d : step)
        if (d <= x)
            seen[sg(x - d)] = tag;
    int g = 0;
    while (g < (int)seen.size() && seen[g] == tag)
        ++g;
    return memo[x] = g;
}

void solve() {
    cin >> m;
    step.resize(m);
    for (int &d : step) cin >> d;
    cin >> n;
    vector<int> heap(n);
    int V = 0;
    for (int &x : heap) {
        cin >> x;
        V = std::max(V, x);
    }
    memo.assign(V + 1, -1);
    seen.assign(m + 1, 0);
    stamp = 0;
    int sum = 0;
    for (int x : heap)
        sum ^= sg(x);
    cout << (sum == 0 ? "no\n" : "yes\n");
}
