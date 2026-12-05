#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <set>

using namespace std;

int replaceDigits(int source, int digit1, int digit2) {
    if (source == 0 & digit1 == 0)
        return digit2;
    int result = 1;
    while (source > 0) {
        result = result * 10 + (source % 10 == digit1 ? digit2 : source % 10);
        source /= 10;
    }
    int result2 = 0;
    while (result > 0) {
        result2 = result2 * 10 + result % 10;
        result /= 10;
    }
    return result2 / 10;
}

int toOctalDec(int source) {
    int result = 1;
    while (source > 0) {
        result = result * 10 + source % 8;
        source /= 8;
    }
    int result2 = 0;
    while (result > 0) {
        result2 = result2 * 10 + result % 10;
        result /= 10;
    }
    return result2 / 10;
}

int main(int argc, char* argv[]) {
    set<int> prev_layer = {0};
    set<int> next_layer = {};
    set<int> all;
    for (int j = 0; j < 3; j++) {
        for (auto it = prev_layer.begin(); it != prev_layer.end(); it++) {
            next_layer.insert(replaceDigits(*it, 1, 9));
            next_layer.insert(replaceDigits(*it, 0, 7));
            next_layer.insert(*it / 10);
            next_layer.insert(*it * 6);
            next_layer.insert(*it * 9);
            next_layer.insert(*it * 10 + 9);
            next_layer.insert(*it * 10 + 2);
            next_layer.insert(toOctalDec(*it));
            next_layer.insert(*it / 3);
        }
        all.insert(next_layer.begin(), next_layer.end());
        prev_layer = next_layer;
        next_layer.clear();
    }
    int result = 0;
    for (auto it = all.begin(); it != all.end(); it++) {
        result += *it;
    }
    cout << result << "\n";
    return 0;
}
