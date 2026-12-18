#include <algorithm>
#include <bitset>
#include <fstream>
#include <vector>

using namespace std;

const int M = 500;
typedef bitset<M> Set;

int N;
int C[M][M];
Set adj[M];    // adj[w]  - станки, доступные рабочему w
Set radj[M];   // radj[m] - рабочие, доступные станку m
Set unused;    // ещё не посещённые станки (для Куна)
int owner[M];  // owner[m] - рабочий на станке m

// номер первой единицы, M если их нет
int findFirst(const Set& s) {
    static const Set low(~0ULL);  // маска на младшие 64 бита
    for (int i = 0; i < M; i += 64) {
        unsigned long long block = ((s >> i) & low).to_ullong();
        if (block) return i + __builtin_ctzll(block);
    }
    return M;
}

bool augment(int w) {
    for (Set c = adj[w] & unused; c.any(); c = adj[w] & unused) {
        int m = findFirst(c);
        unused.reset(m);
        if (owner[m] < 0 || augment(owner[m])) {
            owner[m] = w;
            return true;
        }
    }
    return false;
}

bool check(int prod) {
    for (int i = 0; i < N; i++) {
        adj[i].reset();
        radj[i].reset();
        owner[i] = -1;
    }
    for (int w = 0; w < N; w++)
        for (int m = 0; m < N; m++)
            if (C[w][m] >= prod) {
                adj[w].set(m);
                radj[m].set(w);
            }
    for (int w = 0; w < N; w++) {
        unused.set();
        if (!augment(w)) return false;
    }
    return true;
}

int main() {
    ifstream in("input.in");
    ofstream out("output.out");

    in >> N;
    vector<int> values;
    values.reserve(N * N);
    for (int w = 0; w < N; w++)
        for (int m = 0; m < N; m++) {
            in >> C[w][m];
            values.push_back(C[w][m]);
        }

    // бинпоиск по значениям из матрицы
    sort(values.begin(), values.end());
    values.erase(unique(values.begin(), values.end()), values.end());

    int l = 0, r = (int)values.size() - 1;
    while (l < r) {
        int mid = (l + r + 1) / 2;
        if (check(values[mid]))
            l = mid;
        else
            r = mid - 1;
    }
    int best = values[l];
    check(best);

    vector<int> machine(N), next(N), q(N);
    for (int m = 0; m < N; m++) machine[owner[m]] = m;

    Set freeWorkers;
    freeWorkers.set();

    // лексикографически первое решение: один BFS на рабочего
    for (int w = 0; w < N; w++) {
        freeWorkers.reset(w);
        int old = machine[w];

        Set rest = freeWorkers;
        Set reach;
        reach.set(old);
        int head = 0, tail = 0;
        q[tail++] = old;

        while (head < tail) {
            int x = q[head++];
            Set c = radj[x] & rest;
            rest &= ~c;
            while (c.any()) {
                int u = findFirst(c);
                c.reset(u);
                next[u] = x;
                reach.set(machine[u]);
                q[tail++] = machine[u];
            }
        }

        int target = findFirst(adj[w] & reach);
        if (target == old) continue;

        // перестановка вдоль цикла
        int u = owner[target];
        machine[w] = target;
        owner[target] = w;
        while (true) {
            int x = next[u];
            int v = owner[x];
            machine[u] = x;
            owner[x] = u;
            if (x == old) break;
            u = v;
        }
    }

    out << best << '\n';
    for (int w = 0; w < N; w++) {
        if (w) out << ' ';
        out << machine[w] + 1;
    }
}