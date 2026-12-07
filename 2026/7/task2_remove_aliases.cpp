#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <array>
#include <vector>
#include <deque>
#include <map>
#include <set>

using namespace std;

enum struct StepType { At, Between, From, BetweenLeft, BetweenRight};

struct Step {
    string name;
    StepType type;
    string between1, between2;
    int x, y;
};

int isAlias(Step s1, Step s2) {
    if (s1.type == s2.type
        && s1.between1 == s2.between1
        && s1.between2 == s2.between2
        && s1.x == s2.x && s1.y == s2.y)
        return 1;
    if (s1.type == s2.type
        && s1.name == s2.name
        && s1.between2 == s2.between2
        && s1.x == s2.x && s1.y == s2.y)
        return 2;
    if (s1.type == s2.type
        && s1.name == s2.name
        && s1.between1 == s2.between1
        && s1.x == s2.x && s1.y == s2.y)
        return 3;
    if (s1.type == StepType::Between && s2.type == StepType::Between
        && s1.name == s2.name
        && s1.between1 == s2.between2)
        return 4;
    if (s1.type == StepType::Between && s2.type == StepType::Between
        && s1.name == s2.name
        && s1.between2 == s2.between1)
        return 5;
    return 0;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Incorrect number of arguments, expected: 2\n";
        return 1;
    }
    ifstream ifs(argv[1]);
    if (!ifs) {
        cout << "Unable to open file " << argv[1] << "\n";
        return 1;
    }

    // map<string, pair<int, int>> coords;
    vector<Step> steps;
    string line, word;
    vector<string> words;
    stringstream line_s;
    int x, y, comma;

    while (getline(ifs, line, '\n')) {
        line_s = stringstream(line);
        words.clear();
        while (getline(line_s, word, ' ')) {
            words.push_back(word);
        }
        if (words[2] == "at") { //A is at 10606,13707
            comma = words[3].find(',');
            x = stoi(words[3].substr(0, comma));
            y = stoi(words[3].substr(comma+1));
            steps.push_back(Step{words[0], StepType::At, "", "", x, y});
        }
        else if (words[2] == "between") { // SHOVEL is between F and C
            steps.push_back(Step{words[0], StepType::Between, words[3], words[5], 0, 0});
        }
        else { // C is -91,+60 from D
            comma = words[2].find(',');
            x = stoi(words[2].substr(0, comma));
            y = stoi(words[2].substr(comma+1));
            steps.push_back(Step{words[0], StepType::From, words[4], "", x, y});
        }
    }

    for (size_t i = 0; i < steps.size(); i++) {
        for (size_t j = i+1; j < steps.size(); j++) {
            bool t = true;
            string r1, r2;
            switch (isAlias(steps[i], steps[j])) {
                case 1:
                    r1 = steps[j].name;
                    r2 = steps[i].name;
                    break;
                case 2:
                    r1 = steps[j].between1;
                    r2 = steps[i].between1;
                    break;
                case 3:
                    r1 = steps[j].between2;
                    r2 = steps[i].between2;
                    break;
                case 4:
                    r1 = steps[j].between1;
                    r2 = steps[i].between2;
                    break;
                case 5:
                    r1 = steps[j].between2;
                    r2 = steps[i].between1;
                    break;
                default:
                    t = false;
            }
            if (r1 == "X") {
                r1 = r2;
                r2 = "X";
            }
            if (!t) continue;
            // cout << "aliases: " << r1 << " & " << r2 << "\n"; 
            for (size_t k = 0; k < steps.size(); k++) {
                if (steps[k].name == r1)
                    steps[k].name = r2;
                if (steps[k].between1 == r1)
                    steps[k].between1 = r2;
                if (steps[k].between2 == r1)
                    steps[k].between2 = r2;
            }
        }
    }

    for (size_t i = 0; i < steps.size(); i++) {
        Step step = steps[i];
        switch(step.type) {
            case StepType::At:
                cout << step.name << " is at " << step.x << "," << step.y << "\n";
                break;
            case StepType::Between:
                if (step.between1 < step.between2)
                    cout << step.name << " is between " << step.between1 << " and " << step.between2 << "\n";
                else
                    cout << step.name << " is between " << step.between2 << " and " << step.between1 << "\n";
                break;
            case StepType::From:
                cout << step.name << " is " << step.x << "," << step.y << " from " << step.between1 << "\n";
                break;
        }
    }

    return 0;
}
