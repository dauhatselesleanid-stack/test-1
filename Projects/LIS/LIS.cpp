#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin.is_open()) return 0;

    int n;
    if (!(fin >> n)) return 0;

    if (n == 0) {
        fout << 0 << "\n";
        return 0;
    }

    long long* a = new long long[n];
    for (int i = 0; i < n; ++i) {
        fin >> a[i];
    }

    long long* tails = new long long[n];
    int len = 0;

    for (int i = 0; i < n; ++i) {
        long long x = a[i];
        
        int left = 0;
        int right = len;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (tails[mid] >= x) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }
        
        tails[left] = x;
        if (left == len) {
            len++;
        }
    }

    fout << len << "\n";

    delete[] tails;
    delete[] a;

    return 0;
}