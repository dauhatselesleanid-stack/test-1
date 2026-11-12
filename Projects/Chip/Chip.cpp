#include<fstream>
#include<vector>

using namespace std;

int main(){
    ofstream out("output.txt");
    ifstream in("input.txt");

    int t, k, n;

    in >> t;
    
    for (int i{0}; i < t; i++){
    in >> n >> k;

    vector<long long> Comb(n + 1, 0);
    long long sum{0};
       Comb[1] = 1;
        for (int j = 2; j <= n; j++){
            sum = (sum + Comb[j - 1]) % 1000000007;
            if (j - 1 - k >= 1){
                sum = (sum - Comb[j - 1 - k] + 1000000007) % 1000000007;
            }
            Comb[j] = sum;
        }
        out << Comb[n] << "\n";
    }
    return 0;
}