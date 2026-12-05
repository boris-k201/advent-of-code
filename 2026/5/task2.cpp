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
    bool t = true;
    while(t) {
        for (auto it = prev_layer.begin(); it != prev_layer.end(); it++) {
            next_layer.insert(replaceDigits(*it, 1, 9));
            next_layer.insert(replaceDigits(*it, 0, 7));
            next_layer.insert(*it / 10);
            if (*it * 6 < 10000)
                next_layer.insert(*it * 6);
            if (*it * 9 < 10000)
                next_layer.insert(*it * 9);
            if (*it * 10 + 9 < 10000)
                next_layer.insert(*it * 10 + 9);
            if (*it * 10 + 2 < 10000)
                next_layer.insert(*it * 10 + 2);
            if (toOctalDec(*it) < 10000)
                next_layer.insert(toOctalDec(*it));
            next_layer.insert(*it / 3);
        }
        t = false;
        for (auto it = next_layer.begin(); it != next_layer.end(); it++) {
            if (!all.contains(*it)) {
                t = true;
                break;
            }
        }
        all.insert(next_layer.begin(), next_layer.end());
        prev_layer = next_layer;
        next_layer.clear();
    }
    int result = 0;
    for (auto it = all.begin(); it != all.end(); it++) {
        cout << *it << ", ";
        result += *it;
    }
    cout << "\n";
    cout << result << "\n";
    return 0;
}
