// #include <vector>
// #include <fstream>
// #include <string>
// #include <algorithm>
// using namespace std;

// class DSU {
// private:
//     vector<int> parent;
//     vector<int> sz;
//     int components;

// public:
//     DSU(int n) {
//         parent.resize(n + 1);
//         sz.assign(n + 1, 1);
//         components = n;

//         for (int i = 1; i <= n; i++) {
//             parent[i] = i;
//         }
//     }

//     int find(int v) {
//         if (parent[v] != v) {
//             parent[v] = find(parent[v]);
//         }
//         return parent[v];
//     }

//     void unite(int a, int b) {
//         a = find(a);
//         b = find(b);

//         if (a == b) return;

//         if (sz[a] < sz[b]) {
//             swap(a, b);
//         }

//         parent[b] = a;
//         sz[a] += sz[b];
//         components--;
//     }

//     bool isConnected() {
//         return components == 1;
//     }
// };

// int main() {
//     ifstream fin("input.txt");
//     ofstream fout("output.txt");

//     ios::sync_with_stdio(false);
//     fin.tie(nullptr);

//     int n, m, q;
//     fin >> n >> m >> q;

//     vector<pair<int, int>> roads(m);
//     vector<int> destroyed(q);
//     vector<bool> removed(m, false);

//     for (int i = 0; i < m; i++) {
//         fin >> roads[i].first >> roads[i].second;
//     }

//     for (int i = 0; i < q; i++) {
//         fin >> destroyed[i];
//         destroyed[i]--;
//         removed[destroyed[i]] = true;
//     }

//     DSU dsu(n);

//     for (int i = 0; i < m; i++) {
//         if (!removed[i]) {
//             dsu.unite(roads[i].first, roads[i].second);
//         }
//     }

//     string answer(q, '0');

//     for (int i = q - 1; i >= 0; i--) {
//         if (dsu.isConnected()) {
//             answer[i] = '1';
//         }

//         dsu.unite(
//             roads[destroyed[i]].first,
//             roads[destroyed[i]].second
//         );
//     }

//     fout << answer;

//     fin.close();
//     fout.close();

//     return 0;
// }
