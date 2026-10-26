#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    const int mod = 1000000007;
    vector<vector<int>> DP(n + 1, vector<int>(k + 1, 0));

    for (int i = 0; i <= n; ++i) {
        DP[i][0] = 1;
        for (int j = 1; j <= min(i, k); ++j) {
            DP[i][j] = (DP[i - 1][j - 1] + DP[i - 1][j]) % mod;
        }
    }

    cout << DP[n][k] << endl;

    return 0;
}