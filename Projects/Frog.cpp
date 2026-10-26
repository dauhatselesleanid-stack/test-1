#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    size_t n;
    if (!(cin >> n)) return 0;

    vector<long long> array(n + 1);
    for (size_t i = 1; i <= n; ++i) {
        cin >> array[i];
    }

    vector<long long> F(n + 1, -2);
    vector<size_t> parent(n + 1, 0);

    if (n >= 1) {
        F[1] = array[1];
    }
    if (n >= 2) {
        F[2] = -2;
    }
    if (n >= 3) {
        if (F[1] != -2) {
            F[3] = F[1] + array[3];
            parent[3] = 1;
        }
    }

    for (size_t i = 4; i <= n; ++i) {
        if (F[i - 2] == -2 && F[i - 3] == -2) {
            F[i] = -2;
        } else if (F[i - 2] >= F[i - 3]) {
            F[i] = F[i - 2] + array[i];
            parent[i] = i - 2;
        } else {
            F[i] = F[i - 3] + array[i];
            parent[i] = i - 3;
        }
    }

    if (F[n] == -2) {
        cout << -1 << "\n";
        return 0;
    }

    cout << F[n] << "\n";

    vector<size_t> path;
    size_t curr = n;
    while (curr != 0) {
        path.push_back(curr);
        curr = parent[curr];
    }
    
    reverse(path.begin(), path.end());

    for (size_t i = 0; i < path.size(); ++i) {
        cout << path[i] << (i + 1 == path.size() ? "" : " ");
    }
    cout << "\n";

    return 0;
}