#include <iostream>

using namespace std;

long long Deg(long long base, long long exp) {
    long long res = 1;
    base = base % 1000000007;
    while (exp > 0) {
        if (exp % 2 == 1) {
            res = (res * base) % 1000000007;
        }
        base = (base * base) % 1000000007;
        exp = exp / 2;
    }
    return res;
}

int main() {
    int n, k;
    cin >> n >> k;

    long long* fact = new long long[n + 1];
    fact[0] = 1;
    
    for (int i = 1; i <= n; i++) {
        fact[i] = (fact[i - 1] * i) % 1000000007;
    }

    long long num = fact[n];
    long long denom = (fact[k] * fact[n - k]) % 1000000007;
    
    long long denom_inverse = Deg(denom, 1000000005);
    long long ans = (num * denom_inverse) % 1000000007;

    cout << ans << endl;

    delete[] fact;
    return 0;
}
