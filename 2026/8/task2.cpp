#include <iostream>
#include <string>
#include <cmath>

using namespace std;

int main(int argc, char* argv[]) {
    string seed = "cnksbfmp";
    unsigned long long int ssize = 8;
    unsigned long long int start = 1315 + 100000000000000;
    unsigned long long int length = 16;
    for (unsigned long long int i = start - 1; i < start - 1+ length; i++) {
        unsigned long long int j = i;
        unsigned long long int a = 1, b = 1;
        while (j >= seed.size()) {
            a = (-1 + sqrt(1 + 8 * (j-ssize))) / 2;
            b = (a+1) * (a+2) / 2 - (j-ssize) - 1;
            j = a + b;
        }
        cout << seed[j];
    }
    cout << "\n";
    return 0;
}
