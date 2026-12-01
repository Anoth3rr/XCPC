auto dfs = [&](auto&& self, int u, int fa) -> int {
    int g = 0;
    for (int v : ver[u]) {
        if (v == fa) continue;
        g ^= self(self, v, u) + 1;
    }
    return g;
};

cout << (dfs(dfs, 1, 0) == 0 ? "Bob" : "Alice") << endl;
