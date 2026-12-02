#include <iostream>
#include <vector>
#include <cmath>
#include <string>
using namespace std;

class Summator {
private:
    vector<long long> a;
    vector<long long> b;
    int k;

public:
    Summator(const vector<long long>& arr) {
        a = arr;
        k = (int)sqrt(a.size());

        if (k == 0) {
            k = 1;
        }

        b.assign((a.size() + k - 1) / k, 0);

        for (int i = 0; i < a.size(); i++) {
            b[i / k] += a[i];
        }
    }

    void Add(int i, long long x) {
        a[i] += x;
        b[i / k] += x;
    }

    long long FindSum(int l, int r) {
        int jl = l / k;
        int jr = r / k;

        long long sum = 0;

        if (jl == jr) {
            for (int i = l; i < r; i++) {
                sum += a[i];
            }
        }
        else {
            for (int i = l; i < (jl + 1) * k; i++) {
                sum += a[i];
            }

            for (int j = jl + 1; j < jr; j++) {
                sum += b[j];
            }

            for (int i = jr * k; i < r; i++) {
                sum += a[i];
            }
        }

        return sum;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> a(n);

    for (int i = 0; i < n; i++) {
        cin >> a[i];
    }

    int q;
    cin >> q;

    Summator s(a);

    for (int i = 0; i < q; i++) {
        string type;
        cin >> type;

        if (type == "Add") {
            int index;
            long long x;
            cin >> index >> x;

            s.Add(index, x);
        }
        else if (type == "FindSum") {
            int l, r;
            cin >> l >> r;

            cout << s.FindSum(l, r) << '\n';
        }
    }

    return 0;
}