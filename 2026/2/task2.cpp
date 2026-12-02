#include <iostream>
#include <map>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Incorrect number of arguments, expected: 1\n";
        return 1;
    }
    const string alphabet = "roygbv";
    map<char, int> decodeProgram;
    for (int i = 0; i < alphabet.size(); i++) {
        decodeProgram[alphabet[i]] = i;
    }
    map<char, int> commandCount = {};
    string program = argv[1];
    string optimisedProgram;
    for (int i = 0; i < program.size(); i++) {
        if (commandCount.contains(program[i]))
            commandCount[program[i]] += 1;
        else commandCount[program[i]] = 1;
    }
    while (commandCount.contains(alphabet[0]) && commandCount[alphabet[0]] > 0) {
        optimisedProgram += alphabet[0];
        commandCount[alphabet[0]] -= 1;
    }
    for (int i = alphabet.size() - 1; i > 0; i--) {
        while (commandCount.contains(alphabet[i]) && commandCount[alphabet[i]] > 0) {
            optimisedProgram += alphabet[i];
            commandCount[alphabet[i]] -= 1;
        }
    }
    cout << optimisedProgram << "\n";
    int position = 0, step = 0;
    for (int i = 0; i < optimisedProgram.size(); i++) {
        step = (decodeProgram.at(optimisedProgram[i]) - (position % 6) + 6) % 6;
        if (step == 0) step = 6;
        position += step;
        cout << position << " " << step << " " << optimisedProgram[i] << "\n";
    }
    cout << position << "\n";
    return 0;
}
