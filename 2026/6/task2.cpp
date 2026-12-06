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

int min(int a, int b, int c) {
    if (a <= b && a <= c)
        return a;
    else if (b <= a && b <= c)
        return b;
    return c;
}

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
    distances[3] = calcDistances(lights, corners[3]);

    int side_len = min(distances[0][corners[1]], distances[0][corners[2]], distances[0][corners[3]]);
    
    array<pair<int, int>, 3> ref_coords;
    ref_coords[0] = {47, 30};
    ref_coords[1] = {29, 59};
    ref_coords[2] = {56, 35};

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (distances[i][corners[j]] != side_len)
                continue;
            array<pair<int, int>, 3> coords;
            for (int k = 1; k <= 3; k++) {
                coords[k-1].first = (distances[i][k] + distances[j][k] - 40) / 2;
                coords[k-1].second = (distances[i][k] - distances[j][k] + 40) / 2;
            }
            if (coords[0].first -  coords[1].first  == ref_coords[0].first -  ref_coords[1].first && 
                coords[0].second - coords[1].second == ref_coords[0].second - ref_coords[1].second &&
                coords[0].first -  coords[2].first  == ref_coords[0].first -  ref_coords[2].first && 
                coords[0].second - coords[2].second == ref_coords[0].second - ref_coords[2].second)
                cout << (distances[i][2026] + distances[j][2026] - 40) / 2 + (ref_coords[1].first - coords[1].first) << "," 
                     << (distances[i][2026] - distances[j][2026] + 40) / 2 + (ref_coords[1].second - coords[1].second)<< "\n";
        }
    }
    return 0;
}
