// #include <iostream>
// #include <fstream>
// using namespace std;

// int parent_[500005], sz[500005];

// int find(int x) {
//     int root = x;
//     while (parent_[root] != root) root = parent_[root];
//     while (parent_[x] != root) {          // сжатие путей
//         int next = parent_[x];
//         parent_[x] = root;
//         x = next;
//     }
//     return root;
// }

// int main() {
//     freopen("input.txt", "r", stdin);
//     freopen("output.txt", "w", stdout);

//     int n, q;
//     scanf("%d %d", &n, &q);
//     for (int i = 1; i <= n; i++) {
//         parent_[i] = i;
//         sz[i] = 1;
//     }

//     int comps = n;
//     while (q--) {
//         int u, v;
//         scanf("%d %d", &u, &v);
//         u = find(u);
//         v = find(v);
//         if (u != v) {
//             if (sz[u] < sz[v]) swap(u, v);  // объединение по размеру
//             parent_[v] = u;
//             sz[u] += sz[v];
//             comps--;
//         }
//         printf("%d\n", comps);
//     }
//     return 0;
// }

#include <iostream>
#include <fstream>
using namespace std;

int parent[500005], sz[500005];

int find(int x) {
    int root = x;
    while (parent[root] != root) root = parent[root];
    while (parent[x] != root) {
        int next = parent[x];
        parent[x] = root;
        x = next;
    }
    return root;
}

int main() {
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);

    int n, q;
    scanf("%d %d", &n, &q);
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
        sz[i] = 1;
    }

    int comps = n;
    while (q--) {
        int u, v;
        scanf("%d %d", &u, &v);
        u = find(u);
        v = find(v);
        if (u != v) {
            if (sz[u] < sz[v]) swap(u, v); 
            parent[v] = u;
            sz[v] += sz[u];
            comps--;
        }
        printf("%d\n", comps);
    }
    return 0;
}