#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ifstream fin("in.txt");
    ofstream fout("out.txt");

    if (!fin.is_open()) return 0;

    long long x, y, z;
    if (!(fin >> x >> y >> z)) return 0;

    string a, b;
    if (!(fin >> a >> b)) return 0;

    int n = 0;
    while (a[n] != '\0') {
        n++;
    }

    int m = 0;
    while (b[m] != '\0') {
        m++;
    }

    long long** ans = new long long*[n + 1];
    for (int i = 0; i <= n; ++i) {
        ans[i] = new long long[m + 1];
    }

    ans[0][0] = 0;
    for (int i = 1; i <= n; ++i) {
        ans[i][0] = i * x;
    }
    for (int j = 1; j <= m; ++j) {
        ans[0][j] = j * y;
    }

    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
            long long del = ans[i - 1][j] + x;
            long long ins = ans[i][j - 1] + y;
            long long rep = ans[i - 1][j - 1] + (a[i - 1] == b[j - 1] ? 0 : z);
            
            ans[i][j] = min({del, ins, rep});
        }
    }

    fout << ans[n][m] << "\n";

    for (int i = 0; i <= n; ++i) {
        delete[] ans[i];
    }
    delete[] ans;

    return 0;
}
