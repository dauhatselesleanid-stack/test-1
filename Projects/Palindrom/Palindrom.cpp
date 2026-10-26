#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>

using namespace std;

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) return 0;

    string s;
    if (!(fin >> s)) return 0;

    int n = 0;
    while (s[n] != '\0') {
        n++;
    }

    if (n == 0) {
        fout << 0 << "\n\n";
        return 0;
    }

    int** str = new int*[n];
    for (int i = 0; i < n; ++i) {
        str[i] = new int[n];
        for (int j = 0; j < n; ++j) {
            str[i][j] = 0;
        }
    }

    for (int i = 0; i < n; ++i) {
        str[i][i] = 1;
    }

    for (int len = 2; len <= n; ++len) {
        for (int i = 0; i <= n - len; ++i) {
            int j = i + len - 1;
            if (s[i] == s[j]) {
                if (i + 1 <= j - 1) {
                    str[i][j] = str[i + 1][j - 1] + 2;
                } else {
                    str[i][j] = 2;
                }
            } else {
                str[i][j] = max(str[i + 1][j], str[i][j - 1]);
            }
        }
    }

    fout << str[0][n - 1] << "\n";

    string left = "";
    string right = "";
    int i = 0;
    int j = n - 1;

    while (i <= j) {
        if (i == j) {
            left += s[i];
            break;
        }
        if (s[i] == s[j]) {
            left += s[i];
            right += s[j];
            i++;
            j--;
        } else {
            if (str[i + 1][j] >= str[i][j - 1]) {
                i++;
            } else {
                j--;
            }
        }
    }

    reverse(right.begin(), right.end());
    fout << left << right << "\n";

    for (int k = 0; k < n; ++k) {
        delete[] str[k];
    }
    delete[] str;

    return 0;
}