#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

enum InstructionType { Add, Sub };
enum ConditionType   { None, Less, Greater };

struct Instruction {
    InstructionType type = InstructionType::Add;
    long long int value = 0;
    ConditionType ctype = ConditionType::None;
    long long int cvalue = 0;
    
};

class Accumulator {
private:
    vector<Instruction> instructions;
public:
    void readInstruction(stringstream &line) {
        Instruction i;
        vector<string> words;
        string word;
        while (getline(line, word, ' ')) {
            words.push_back(word);
        }
        if (words[3] == "+") {
            i.type = InstructionType::Add;
            i.value = stoll(words[4]);
        } else if (words[3] == "-") {
            i.type = InstructionType::Sub;
            i.value = stoll(words[2]);
        } else {
            cout << "Mangled instruction received\n";
            return;
        }
        if (words.size() == 9) {
            i.cvalue = stoll(words[8]);
            if (words[7] == "<") {
                i.ctype = ConditionType::Less;
            } else if (words[7] == ">") {
                i.ctype = ConditionType::Greater;
            } else {
                cout << "Mangled instruction received\n";
                return;
            }
        }
        instructions.push_back(i);
    }
    long long int calculate (long long int v) {
        for (auto it = instructions.begin(); it != instructions.end(); it++) {
            Instruction i = *it;
            if (i.ctype == ConditionType::Less && v >= i.cvalue || i.ctype == ConditionType::Greater && v <= i.cvalue)
                continue;
            if (i.type == InstructionType::Add)
                v = v + i.value;
            else if (i.type == InstructionType::Sub)
                v = i.value - v;
        }
        return v;
    }
};

int main(int argc, char* argv[]) {
    if (argc != 3) {
        cout << "Incorrect number of arguments, expected: 2\n";
        return 1;
    }
    ifstream ifs(argv[1]);
    if (!ifs) {
        cout << "Unable to read file " << argv[1] << "\n";
        return 1;
    }
    long long int value = stoll(argv[2]);
    Accumulator a;
    string line;
    while (getline(ifs, line)) {
        stringstream ssline(line);
        a.readInstruction(ssline);
    }
    cout << a.calculate(value) << "\n";
    return 0;
}
