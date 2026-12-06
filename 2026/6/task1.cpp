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

map<int, int> calcDistances(map<int, vector<int>> &lights, int startId) {
    set<int> visited;
    map<int, int> result = {{startId, 0}};
    deque<int> q = {startId};
    while (q.size() > 0) {
        int id = q[0];
        q.pop_front();
        if (visited.contains(id))
            continue;
        visited.insert(id);
        // cout << id << " " << visited.size() << "\n";
        for (size_t i = 0; i < lights[id].size(); i++) {
            if (visited.contains(lights[id][i]))
                continue;
            result[lights[id][i]] = result[id] + 1;
            q.push_back(lights[id][i]);
        }
    }
    return result;
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Incorrect number of arguments, expected: 2\n";
        return 1;
    }
    ifstream in(argv[1]);
    map<int, vector<int>> lights;
    int index, from, to;
    string line, to_str;
    stringstream to_stream;
    while (getline(in, line)) {
        index = line.find('-');
        from = stoi(line.substr(0, index));
        if (!lights.contains(from))
            lights[from] = vector<int>();
        to_stream = stringstream(line.substr(index+1));
        while (getline(to_stream, to_str, ',')) {
            to = stoi(to_str);
            lights[from].push_back(to);
            if (!lights.contains(to))
                lights[to] = vector<int>();
            lights[to].push_back(from);
        }
    }
    array<int, 4> corners;
    array<map<int, int>, 4> distances;
    int i = 0;
    for (auto it = lights.begin(); it != lights.end(); it++) {
        if (it->second.size() == 2) {
            corners[i++] = it->first;
        }
    }
    distances[0] = calcDistances(lights, corners[0]);
    distances[1] = calcDistances(lights, corners[1]);
    distances[2] = calcDistances(lights, corners[2]);
    for (auto it = lights.begin(); it != lights.end(); it++) {
        if (distances[0][it->first] == distances[1][it->first] &&
            distances[0][it->first] == distances[2][it->first])
            cout << it->first << "\n";
    }
    return 0;
}
