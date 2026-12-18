#include <algorithm>
#include <climits>
#include <fstream>
#include <queue>
#include <vector>

using namespace std;

template <typename T>
void clearArr(vector<T>& arr) {
    fill(arr.begin(), arr.end(), 0);
}

class Solution {
   private:
    int N;
    vector<vector<int>> C;
    vector<vector<int>> filteredC;
    int productivity;
    // vector<int> workers;
    vector<vector<int>> G;
    vector<int> parent;

   public:
    Solution(int N) :
        N(N),
        C(N + 1, vector<int>(N + 1)),
        // workers(N + 1, 0),
        match(N + 1, 0),
        used(2 * N + 1, 0),
        locked(2 * N + 1, 0),
        filteredC(N + 1),
        G(2 * N + 1),
        parent(2 * N + 1, 0) {}

    void fill(ifstream& in);
    void solve();
    void print(ofstream& out);

   private:
    void getProductivity();
    void filterC(int prod);
    // algorithms
    vector<int> match;
    vector<bool> used;
    vector<bool> locked;
    bool canPutWorkersOnMachines(int prod);
    bool canPutWorker(int worker, int prod);
    void getFirstLexicalSolution();
    bool dfs(int worker, int target);
    // helpers
    int minProductivity;
    int maxProductivity;
    void getMinMaxProductivity();
    void buildG();
    void reverseEdge(int from, int to);
};

int main() {
    ifstream in("input.in");
    ofstream out("output.out");

    int N;
    in >> N;

    Solution s(N);

    s.fill(in);
    s.solve();
    s.print(out);

    return 0;
}

void Solution::solve() {
    getProductivity();
    getFirstLexicalSolution();
}

void Solution::getFirstLexicalSolution() {
    filterC(productivity);
    buildG();

    for (int worker = 1; worker <= N; worker++) {
        int currentMachine = G[worker][0] - N;

        for (int m : filteredC[worker]) {
            if (m == currentMachine) {
                locked[worker] = true;
                locked[N + m] = true;
                break;
            }
            if (locked[N + m]) continue;

            clearArr(used);
            clearArr(parent);

            int target = N + m;
            if (dfs(worker, target)) {
                int cur = target;
                while (cur != worker) {
                    int prev = parent[cur];
                    reverseEdge(prev, cur);
                    cur = prev;
                }
                reverseEdge(target, worker);

                locked[worker] = true;
                locked[target] = true;
                break;
            }
        }
    }
}

void Solution::reverseEdge(int from, int to) {
    auto it = find(G[from].begin(), G[from].end(), to);
    if (it != G[from].end()) {
        G[from].erase(it);
    }
    G[to].push_back(from);
}

bool Solution::dfs(int u, int target) {
    queue<int> q;

    q.push(u);
    used[u] = true;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        if (locked[v]) continue;

        for (int w : G[v]) {
            if (used[w] || locked[w]) continue;
            q.push(w);
            used[w] = true;
            parent[w] = v;
            if (w == target) return true;
        }
    }

    return false;
}

bool Solution::canPutWorkersOnMachines(int prod) {
    filterC(prod);
    clearArr(match);

    for (int worker = 1; worker <= N; worker++) {
        clearArr(used);

        if (!canPutWorker(worker, prod)) {
            return false;
        }
    }

    return true;
}

bool Solution::canPutWorker(int worker, int prod) {
    if (used[worker]) return false;
    used[worker] = true;

    for (int machine : filteredC[worker]) {
        if (!match[machine] || canPutWorker(match[machine], prod)) {
            match[machine] = worker;
            return true;
        }
    }

    return false;
}

void Solution::getProductivity() {
    getMinMaxProductivity();
    vector<int> lastGoodMatch(N + 1);

    while (minProductivity <= maxProductivity) {
        int mid = (minProductivity + maxProductivity) / 2;

        if (canPutWorkersOnMachines(mid)) {
            minProductivity = mid + 1;
            productivity = mid;
            copy(match.begin(), match.end(), lastGoodMatch.begin());
        } else {
            maxProductivity = mid - 1;
        }
    }

    copy(lastGoodMatch.begin(), lastGoodMatch.end(), match.begin());
}

void Solution::filterC(int prod) {
    for (int worker = 1; worker <= N; worker++) {
        filteredC[worker] = {};
    }

    for (int worker = 1; worker <= N; worker++) {
        for (int machine = 1; machine <= N; machine++) {
            if (C[worker][machine] >= prod) {
                filteredC[worker].push_back(machine);
            }
        }
    }
}

void Solution::getMinMaxProductivity() {
    minProductivity = INT_MAX;
    maxProductivity = 0;

    for (int worker = 1; worker <= N; worker++) {
        for (int machine = 1; machine <= N; machine++) {
            minProductivity = min(minProductivity, C[worker][machine]);
            maxProductivity = max(maxProductivity, C[worker][machine]);
        }
    }
}

void Solution::fill(ifstream& in) {
    for (int worker = 1; worker <= N; worker++) {
        for (int machine = 1; machine <= N; machine++) {
            in >> C[worker][machine];
        }
    }
}

void Solution::print(ofstream& out) {
    out << productivity << '\n';
    for (int worker = 1; worker < N; worker++) {
        out << G[worker][0] - N << ' ';
    }
    out << G[N][0] - N;
}

void Solution::buildG() {
    for (int machine = 1; machine <= N; machine++) {
        int worker = match[machine];
        G[worker].push_back(N + machine);

        for (int m : filteredC[worker]) {
            if (m != machine) {
                G[N + m].push_back(worker);
            }
        }
    }
}
