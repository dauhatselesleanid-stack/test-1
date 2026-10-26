#include<fstream>

using namespace std;
int main(){
    ifstream in("input.txt");
    ofstream out("output.txt");

    long long n;
    long long i{0};
     in >> n;

     while (n > 0) {
        if (n % 2 == 1){
            out << i << "\n";
        }
        i++;
        n /= 2;
}
}