#include <cstdio>
#include <fstream>

using namespace std;
// static long long a[2500000], b[2500000];

int main() {
    ofstream out("huffman.out");
    ifstream in("huffman.in");
    
    int n;
    in >> n;
    long long a[n], b[n];
    for (int i = 0; i < n; i++) in >> a[i];

    int i = 0, j = 0, k = 0;
    long long ans = 0;

    for (int l = 0; l < n - 1; l++) {
        long long s = 0;
        for (int t = 0; t < 2; t++) {
            if (i < n && (j >= k || a[i] <= b[j])) s += a[i++];
            else s += b[j++];
        }
        b[k++] = s;
        ans += s;
    }

    out << ans;
    return 0;
}