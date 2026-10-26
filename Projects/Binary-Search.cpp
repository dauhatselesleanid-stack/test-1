#include <iostream>
#include <vector>

using namespace std;

size_t LowerBound(const vector<int>& a, int x) {
    size_t q = 0;
    size_t r = a.size();
    while (q < r) {
        size_t k = q + (r - q) / 2;
        if (x <= a[k]) {
            r = k;
        } else {
            q = k + 1;
        }
    }
    return q;
}

size_t UpperBound(const vector<int>& a, int x) {
    size_t q = 0;
    size_t r = a.size();
    while (q < r) {
        size_t k = q + (r - q) / 2;
        if (x < a[k]) {
            r = k;
        } else {
            q = k + 1;
        }
    }
    return q;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    size_t n;
    cin >> n;

    vector<int> a(n);
    for (size_t i = 0; i < n; ++i) {
        cin >> a[i];
    }

    int k_requests;
    cin >> k_requests;

    for (int i = 0; i < k_requests; ++i) {
        int x;
        cin >> x;

        size_t l = LowerBound(a, x);
        size_t r = UpperBound(a, x);
        
        int b = (l < n && a[l] == x) ? 1 : 0;

        cout << b << " " << l << " " << r << "\n";
    }

    return 0;
}
