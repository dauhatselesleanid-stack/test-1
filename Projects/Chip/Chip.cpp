#include<fstream>
#include<vector>

using namespace std;

int main(){
    ofstream out("output.txt");
    ifstream in("input.txt");

    size_t t, k, n;

    in >> t;
    
    for (size_t i{0}; i < t; i++){
    in >> n >> k;

    vector<long long> Comb(n, 0);
        for(size_t l{1}; l <= k; l++){
            Comb[l]++;
        }

        for (size_t j = 1; j < n; j++){
            for (size_t h{1}; h <= k; h++){
                Comb[j] += Comb[j - h] % 1000000007; 
            }
        }
        out << Comb[n - 1] << "\n";
    }
    return 0;
}