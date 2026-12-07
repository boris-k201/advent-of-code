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
    StepType type;
    string between1, between2;
    int x, y;
};

pair<bool, pair<int, int>> calculate(map<string, vector<Step>> &steps, string node, set<string> &prev) {
    prev.insert(node);
    pair<bool, pair<int, int>> result = {false, {0, 0}};
    vector<Step>* paths = &steps[node];

    // cout << "prev: " << prev.size() << "\n";

    for (size_t i = 0; i < paths->size(); i++) {
        Step step = paths->at(i);
        if (prev.contains(step.between1) || prev.contains(step.between2))
            continue;
        if (step.type == StepType::At) {
            // cout << "At" << " " << step.between1 << " " << step.between2 << " " << step.x << " " << step.y << "\n";
            result = {true, {step.x, step.y}};
            break;
        }
        else if (step.type == StepType::Between) {
            // cout << "Between" << " " << step.between1 << " " << step.between2 << " " << step.x << " " << step.y << "\n";
            pair<bool, pair<int, int>> point2 = calculate(steps, step.between2, prev);
            pair<bool, pair<int, int>> point1 = calculate(steps, step.between1, prev);
            if (point1.first && point2.first) {
                result = {true, {(point1.second.first + point2.second.first) / 2, (point1.second.second + point2.second.second) / 2}};
                break;
            }
        }
        else if (step.type == StepType::BetweenLeft) {
            // cout << "BetweenLeft" << " " << step.between1 << " " << step.between2 << " " << step.x << " " << step.y << "\n";
            pair<bool, pair<int, int>> point2 = calculate(steps, step.between2, prev);
            pair<bool, pair<int, int>> point1 = calculate(steps, step.between1, prev);
            if (point1.first && point2.first) {
                result = {true, {point1.second.first - (point2.second.first - point1.second.first), point1.second.second - (point2.second.second - point1.second.second)}};
                break;
            }
        }
        else if (step.type == StepType::BetweenRight) {
            // cout << "BetweenRight" << " " << step.between1 << " " << step.between2 << " " << step.x << " " << step.y << "\n";
            pair<bool, pair<int, int>> point2 = calculate(steps, step.between2, prev);
            pair<bool, pair<int, int>> point1 = calculate(steps, step.between1, prev);
            if (point1.first && point2.first) {
                result = {true, {point2.second.first + (point2.second.first - point1.second.first), point2.second.second + (point2.second.second - point1.second.second)}};
                break;
            }
        }
        else if (step.type == StepType::From){
            // cout << "From" << " " << step.between1 << " " << step.between2 << " " << step.x << " " << step.y << "\n";
            pair<bool, pair<int, int>> point = calculate(steps, step.between1, prev);
            if (point.first) {
                result = {true, {point.second.first + step.x, point.second.second + step.y}};
                break;
            }
        }
    }
    prev.erase(node);
    return result;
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
    map<string, vector<Step>> steps;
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
        if (!steps.contains(words[0]))
            steps[words[0]] = vector<Step>();
        if (words[2] == "at") { //A is at 10606,13707
            comma = words[3].find(',');
            x = stoi(words[3].substr(0, comma));
            y = stoi(words[3].substr(comma+1));
            steps[words[0]].push_back(Step{StepType::At, "", "", x, y});
        }
        else if (words[2] == "between") { // SHOVEL is between F and C
            steps[words[0]].push_back(Step{StepType::Between, words[3], words[5], 0, 0});
            if (!steps.contains(words[3]))
                steps[words[3]] = vector<Step>();
            if (!steps.contains(words[5]))
                steps[words[5]] = vector<Step>();
            steps[words[3]].push_back(Step{StepType::BetweenLeft, words[0], words[5], 0, 0});
            steps[words[5]].push_back(Step{StepType::BetweenRight, words[3], words[0], 0, 0});
        }
        else { // C is -91,+60 from D
            comma = words[2].find(',');
            x = stoi(words[2].substr(0, comma));
            y = stoi(words[2].substr(comma+1));
            steps[words[0]].push_back(Step{StepType::From, words[4], "", x, y});
            if (!steps.contains(words[4]))
                steps[words[4]] = vector<Step>();
            steps[words[4]].push_back(Step{StepType::From, words[0], "", -x, -y});
        }
    }

    set<string> prev = {};
    pair<bool, pair<int, int>> result = calculate(steps, "X", prev);
    cout << result.first << " " << result.second.first << " " << result.second.second << "\n";
    return 0;
}
