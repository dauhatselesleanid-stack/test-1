#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    size_t n;
    if (!(cin >> n)) return 0;

    vector<int> a(n);
    for (size_t i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<int> b(n);
    for (size_t i = 0; i < n; ++i) {
        cin >> b[i];
    }

    vector<vector<int>> ans(n + 1, vector<int>(n + 1, 0));

    for (size_t i = 1; i <= n; ++i) {
        for (size_t j = 1; j <= n; ++j) {
            if (a[i - 1] == b[j - 1]) {
                ans[i][j] = ans[i - 1][j - 1] + 1;
            } else {
                ans[i][j] = max(ans[i - 1][j], ans[i][j - 1]);
            }
        }
    }

    cout << ans[n][n] << "\n";

    vector<size_t> i_for_a;
    vector<size_t> i_for_b;

    size_t i = n;
    size_t j = n;

    while (i > 0 && j > 0) {
        if (a[i - 1] == b[j - 1]) {
            i_for_a.push_back(i - 1);
            i_for_b.push_back(j - 1);
            --i;
            --j;
        } else if (ans[i - 1][j] >= ans[i][j - 1]) {
            --i;
        } else {
            --j;
        }
    }

    reverse(i_for_a.begin(), i_for_a.end());
    reverse(i_for_b.begin(), i_for_b.end());

    for (size_t idx = 0; idx < i_for_a.size(); ++idx) {
        cout << i_for_a[idx] << (idx + 1 == i_for_a.size() ? "" : " ");
    }
    cout << "\n";

    for (size_t idx = 0; idx < i_for_b.size(); ++idx) {
        cout << i_for_b[idx] << (idx + 1 == i_for_b.size() ? "" : " ");
    }
    cout << "\n";

    return 0;
}