#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;

int calcMinPrice(string line) {
    string tmp_line = line;
    for (size_t i = 1; i < line.size(); i++) {
        bool t = true;
        for (size_t j = i; j < line.size(); j++) {
            if (!(line[j] == '?' || line[j%i] == '?' || line[j%i] == line[j])) {
                t = false;
                break;
            }
            if (line[j] == '?' && line[j%i] != '?')
                line[j] = line[j%i];
            else if (line[j] != '?' && line[j%i] == '?')
                line[j%i] = line[j];
        }
        if (t) {
            return i;
        }
        line = tmp_line;
    }
    return line.size();
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Invalid number of arguments, expected: 1\n";
        return 1;
    }
    ifstream in(argv[1]);
    string line;
    int result = 0, line_result;
    while (getline(in, line)) {
        line_result = calcMinPrice(line);
        result += line_result;
        cout << line << " " << line_result << "\n";
    }
    cout << result << "\n";
    return 0;
}
