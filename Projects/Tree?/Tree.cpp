#include <fstream>
#include <vector>
#include <queue>

using namespace std;

bool bfs(int start, int n, const vector<vector<int>>& a) {
    queue<int> q;
    vector<bool> visited(n);

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int u = 0; u < n; ++u) {
            if (a[v][u] && !visited[u]) {
                visited[u] = true;
                q.push(u);
            }
        }
    }
    for (int i{0}; i < n; ++i) if (!visited[i]) return false;
    return true;
}

int Sum(const vector<vector<int>>& a, int n){
       int Sum{0};
        for (int j{0}; j < n; ++j) {
            for (int k{0}; k < n; ++k) {
                 Sum += a[j][k];
            }
        }
    return Sum;
}

int main() {
    ifstream in("input.txt");
    ofstream out("output.txt");

    int n;
    in >> n;

    vector<vector<int>> a(n, vector<int>(n));

    for (int j{0}; j < n; ++j) {
        for (int k{0}; k < n; ++k) {
             in >> a[j][k];
        }
    }

    if (bfs(0, n, a) && (Sum(a, n) == n - 1 || Sum(a, n) == 2 * n - 2)) out << "Yes";
    else out << "No";

    return 0;
}