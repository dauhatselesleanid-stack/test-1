#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

int main() {
    // Подключаем файлы для ввода и вывода
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) return 0;

    int s;
    if (!(fin >> s)) return 0;

    long long* v = new long long[s + 1];
    for (int i = 1; i <= s; ++i) {
        long long rows, cols;
        fin >> rows >> cols;
        v[i - 1] = rows;
        v[i] = cols;
    }

    long long** ans = new long long*[s];
    for (int i = 0; i < s; ++i) {
        ans[i] = new long long[s];
        for (int j = 0; j < s; ++j) {
            ans[i][j] = 0;
        }
    }

    for (int len = 2; len <= s; ++len) {
        for (int i = 0; i <= s - len; ++i) {
            int j = i + len - 1;
            ans[i][j] = -1; 

            for (int k = i; k < j; ++k) {
                long long cost = ans[i][k] + ans[k + 1][j] + v[i] * v[k + 1] * v[j + 1];
                if (ans[i][j] == -1 || cost < ans[i][j]) {
                    ans[i][j] = cost;
                }
            }
        }
    }

    fout << ans[0][s - 1] << "\n";

    for (int i = 0; i < s; ++i) {
        delete[] ans[i];
    }
    delete[] ans;
    delete[] v;

    return 0;
}
