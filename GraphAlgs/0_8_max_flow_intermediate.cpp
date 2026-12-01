#include <algorithm>
#include <climits>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

class Solution {
   private:
    int n, m;
    vector<vector<long long>> capacity;
    vector<int> parents;
    long long maxFlow;
    bool bfs();

   public:
    Solution(int n, int m) : n(n), m(m), capacity(n + 1, vector<long long>(n + 1, 0)), parents(n + 1), maxFlow(0) {
        parents[1] = -1;
    }

    void fill();
    void solve();
    void print();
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

void Solution::fill() {
    int u, v;
    long long w;

    for (int i = 0; i < m; i++) {
        cin >> u >> v >> w;
        capacity[u][v] += w;
    }
}

bool Solution::bfs() {
    for (int i = 2; i <= n; i++) {
        parents[i] = 0;
    }

    queue<int> q;
    q.push(1);

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v = 1; v <= n; v++) {
            if (capacity[u][v] && !parents[v]) {
                parents[v] = u;
                if (v == n) return true;
                q.push(v);
            }
        }
    }

    return false;
}

void Solution::solve() {
    while (bfs()) {
        long long flow = LLONG_MAX;

        for (int v = n; v != 1; v = parents[v]) {
            int u = parents[v];
            flow = min(flow, capacity[u][v]);
        }

        for (int v = n; v != 1; v = parents[v]) {
            int u = parents[v];
            capacity[u][v] -= flow;
            capacity[v][u] += flow;
        }

        maxFlow += flow;
    }
}

void Solution::print() {
    cout << maxFlow;
}