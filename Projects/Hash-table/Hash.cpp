#include <vector>
#include <fstream>
using namespace std;

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    int m, c, n;
    fin >> m >> c >> n;

    vector<long long> table(m, -1);

    for (int j = 0; j < n; j++) {
        long long x;
        fin >> x;

        for (int i = 0; i < m; i++) {
            int pos = (x % m + c * i) % m;

            if (table[pos] == x) {
                break;
            }

            if (table[pos] == -1) {
                table[pos] = x;
                break;
            }
        }
    }

    for (int i = 0; i < m; i++) {
        if (i > 0) fout << " ";
        fout << table[i];
    }

    return 0;
}