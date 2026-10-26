#include <vector>
#include<fstream>
#include<iostream>
using namespace std;

int main() {
    // fstream in("input.txt");
    // fstream out("output.txt");
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int n;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++){
         cin >> a[i];
    }

    for (int i = 1; 2 * i <= n; i++) {
        if (a[i] > a[2 * i]) {
            cout << "No";
            return 0;
        }
        if (2 * i + 1 <= n && a[i] > a[2 * i + 1]) {
            cout << "No";
            return 0;
        }
    }

    cout << "Yes";
    return 0;
}