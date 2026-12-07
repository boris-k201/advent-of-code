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

enum struct StepType { At, Between, From };

struct Step {
    StepType type;
    string between1, between2;
    int from1, from2, x, y;

    pair<int, int> calculate(map<string, Step> &steps) {
        if (type == StepType::At)
            return {x, y};
        else if (type == StepType::Between) {
            pair<int, int> point1 = steps[between1].calculate(steps);
            pair<int, int> point2 = steps[between2].calculate(steps);
            return {(point1.first + point2.first) / 2, (point1.second + point2.second) / 2};
        }
        else {
            pair<int, int> point = steps[between1].calculate(steps);
            return {point.first + from1, point.second + from2};
        }
    }
};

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
    map<string, Step> steps;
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
            steps[words[0]] = Step{StepType::At, "", "", 0, 0, x, y};
        }
        else if (words[2] == "between") { // SHOVEL is between F and C
            steps[words[0]] = Step{StepType::Between, words[3], words[5], 0, 0, 0, 0};
        }
        else { // C is -91,+60 from D
            comma = words[2].find(',');
            x = stoi(words[2].substr(0, comma));
            y = stoi(words[2].substr(comma+1));
            steps[words[0]] = Step{StepType::From, words[4], "", x, y, 0, 0};
        }
    }
    pair<int, int> result = steps["SHOVEL"].calculate(steps);
    cout << result.first << " " << result.second << "\n";
    return 0;
}
