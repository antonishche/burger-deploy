#include <algorithm>
#include <climits>
#include <iostream>
#include <map>
#include <queue>
#include <vector>

using namespace std;
struct Edge;

class Solution {
   private:
    int n, m;
    vector<vector<Edge>> G;
    vector<int> level;
    vector<int> ptr;
    long long maxFlow;

   public:
    Solution(int n, int m) : n(n), m(m), G(n + 1), level(n + 1), ptr(n + 1), maxFlow(0) {
        level[1] = 1;
    }

    void fill();
    void solve();
    void print();

   private:
    bool bfs();
    long long dfs(int u, long long pushed);
    // helpers
    void clearLevel();
    void clearPtr();
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    Solution s(n, m);

    s.fill();
    s.solve();
    s.print();

    return 0;
}

struct Edge {
    int to;
    int rev;
    long long cap;
    Edge(int to, int rev, long long cap) : to(to), rev(rev), cap(cap) {}
};

void Solution::fill() {
    int u, v;
    long long w;

    for (int i = 0; i < m; i++) {
        cin >> u >> v >> w;
        G[u].emplace_back(v, G[v].size(), w);
        G[v].emplace_back(u, G[u].size() - 1, 0);
    }
}

void Solution::solve() {
    while (bfs()) {
        clearPtr();

        while (long long pushed = dfs(1, LLONG_MAX)) {
            maxFlow += pushed;
        }
    }
}

void Solution::print() {
    cout << maxFlow;
}

bool Solution::bfs() {
    clearLevel();

    queue<int> q;
    q.push(1);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (Edge& e : G[u]) {
            if (e.cap && !level[e.to]) {
                level[e.to] = level[u] + 1;
                q.push(e.to);
            }
        }
    }

    return level[n];
}

long long Solution::dfs(int u, long long pushed) {
    if (pushed == 0) return 0;
    if (u == n) return pushed;

    for (int& cid = ptr[u]; (int)cid < G[u].size(); cid++) {
        Edge& e = G[u][cid];
        if (level[e.to] != level[u] + 1 || e.cap == 0) continue;

        long long tr = dfs(e.to, min(pushed, e.cap));
        if (tr == 0) continue;
        e.cap -= tr;
        G[e.to][e.rev].cap += tr;
        return tr;
    }

    return 0;
}

void Solution::clearLevel() {
    for (int i = 2; i <= n; i++) {
        level[i] = 0;
    }
}

void Solution::clearPtr() {
    for (int i = 1; i <= n; i++) {
        ptr[i] = 0;
    }
}
