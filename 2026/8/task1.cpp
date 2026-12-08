#include <iostream>
#include <string>
#include <cmath>

using namespace std;

string reverse(string source) {
    for (size_t i = 0; i < source.size() / 2; i++)
        swap(source[i], source[source.size()-1-i]);
    return source;
}

int main(int argc, char* argv[]) {
    string seed = "cnksbfmp";
    int start = 1315;
    int length = 16;
    for (int step = 1; seed.size() < start + length; step++) {
        seed += reverse(seed.substr(step-1, step));
    }
    cout << seed.substr(start-1, length) << "\n";
    return 0;
}
