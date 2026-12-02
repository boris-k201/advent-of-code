#include <iostream>
#include <map>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Incorrect number of arguments, expected: 1\n";
        return 1;
    }
    const map<char, int> decodeProgram = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    string program = argv[1];
    int position = 0, step = 0;
    for (int i = 0; i < program.size(); i++) {
        step = (decodeProgram.at(program[i]) - (position % 6) + 6) % 6;
        if (step == 0) step = 6;
        position += step;
        cout << position << " " << step << " " << program[i] << "\n";
    }
    cout << position << "\n";
    return 0;
}
