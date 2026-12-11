#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>

using namespace std;

using lli = long long int;

enum InstructionType { Add, Sub };
enum ConditionType   { None, Less, Greater };

struct Instruction {
    InstructionType type = InstructionType::Add;
    lli value = 0;
    ConditionType ctype = ConditionType::None;
    lli cvalue = 0;
    string toString() {
        stringstream result;
        result << "acc = ";
        switch(type) {
        case InstructionType::Sub:
            result << "acc + " << value;
            break;
        case InstructionType::Add:
            result << value << " - acc";
            break;
        }
        switch(ctype) {
        case ConditionType::Less:
            result << " if acc < " << cvalue;
            break;
        case ConditionType::Greater:
            result << " if acc > " << cvalue;
            break;
        }
        return result.str();
    }
};

struct Result {
    lli value;
    bool isless = false, isgreater = false;
    lli lessthan = 2<<31, greaterthan = -2<<31;
};
bool operator<(const Result &a, const Result &b)
{
    return a.value < b.value;
}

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
    lli calculate (lli v, int start = 0) {
        auto begin = instructions.begin() + start;
        for (auto it = begin; it != instructions.end(); it++) {
            Instruction i = *it;
            if (i.ctype == ConditionType::Less && v >= i.cvalue || i.ctype == ConditionType::Greater && v <= i.cvalue) {
                continue;
            }
            if (i.type == InstructionType::Add) {
                v = v + i.value;
            } else if (i.type == InstructionType::Sub) {
                v = i.value - v;
            }
        }
        return v;
    }
    set<lli> uncalculate(lli v) {
        set<lli> options = {v}, new_options = {};
        int i = 1;
        for (auto it = instructions.rbegin(); it != instructions.rend(); it++) {
            new_options.clear();
            for (auto it2 = options.begin(); it2 != options.end(); it2++) {
                lli v2 = *it2;
                if (it->type == InstructionType::Add) {
                    v2 = v2 - it->value;
                } else if (it->type == InstructionType::Sub) {
                    v2 = it->value - v2;
                }

                if (it->ctype == ConditionType::None) {
                    new_options.insert(v2);
                } else {
                    if (calculate(*it2, instructions.size() - i) == v)
                        new_options.insert(*it2);
                    if (it->ctype == ConditionType::Less && v2 < it->cvalue) {
                        new_options.insert(v2);
                    } else if (it->ctype == ConditionType::Greater && v2 > it->cvalue) {
                        new_options.insert(v2);
                    }
                }
            }
            options = new_options;
            cout << i++ << " " << it->toString() << "\n";
        }

        return options;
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
    Accumulator a;
    lli value = stoll(argv[2]);
    string line;
    while (getline(ifs, line)) {
        stringstream ssline(line);
        a.readInstruction(ssline);
    }
    set<lli> options = a.uncalculate(value);
    cout << "options.size() = " << options.size() << "\n";
    for (auto it = options.begin(); it != options.end(); it++) {
        cout << "a.calculate(" << *it << ") = " << a.calculate(*it) << "\n";
    }
    return 0;
}
