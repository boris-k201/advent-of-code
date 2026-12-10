#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <deque>
#include <array>
#include <map>

using namespace std;

enum TileType {Path, Crystal, Robot, Shelter};

struct Region {
    vector<vector<TileType>> tiles = {};
    void addRow(string line) {
        map<char, TileType> convert = {{'.', TileType::Path}, {'#', TileType::Crystal}, {'@', TileType::Robot}, {'S', TileType::Shelter}};
        tiles.push_back(vector<TileType>());
        tiles.back().reserve(line.size());
        for (auto it = line.begin(); it != line.end(); it++) {
            tiles.back().push_back(convert[*it]);
        }
    }
    void print() {
        map<TileType, char> convert = {{TileType::Path, '.'}, {TileType::Crystal, '#'}, {TileType::Robot, '@'}, {TileType::Shelter, 'S'}};
        for (size_t y = 0; y < tiles.size(); y++) {
            for (size_t x = 0; x < tiles.front().size(); x++) {
                cout << convert[tiles[y][x]];
            }
            cout << "\n";
        }
    }
    unsigned long long int getRobotPath(array<size_t, 2> robot) {
        deque<array<size_t, 2>> q = { robot };
        map<array<size_t, 2>, unsigned long long int> distances = {{robot, 0}};
        array<size_t, 2> head = q.front();
        array<array<size_t, 2>, 4> directions;
        unsigned long long int result;
        while (tiles[head[1]][head[0]] != TileType::Shelter) {
            head = q.front();
            q.pop_front();
            directions[0] = {head[0]-1, head[1]};
            directions[1] = {head[0]+1, head[1]};
            directions[2] = {head[0], head[1]-1};
            directions[3] = {head[0], head[1]+1};
            for (size_t i = 0; i < directions.size(); i++) {
                if (tiles[directions[i][1]][directions[i][0]] != TileType::Crystal && !distances.contains(directions[i])) {
                    distances[directions[i]] = distances[head] + 1;
                    q.push_back(directions[i]);
                }
            }
        }
        return distances[head];
        // head = q.front();
//        while (distances[head] > 0) {
//            result.push_back(head);
//            directions[0] = {head[0]-1, head[1]};
//            directions[1] = {head[0]+1, head[1]};
//            directions[2] = {head[0], head[1]-1};
//            directions[3] = {head[0], head[1]+1};
//            for (size_t i = 0; i < directions.size(); i++) {
//                if (tiles[directions[i][1]][directions[i][0]] != TileType::Crystal && distances[directions[i]] < distances[head]) {
//                    head = directions[i];
//                }
//            }
//        }
//        return result;
    }
    unsigned int calcDistances() {
        vector<array<size_t, 2>> robots;
        unsigned long long int result = 0;
        for (size_t y = 0; y < tiles.size(); y++) {
            for (size_t x = 0; x < tiles.front().size(); x++) {
                if (tiles[y][x] == TileType::Robot) {
                    robots.push_back(array<size_t, 2>{x, y});
                }
            }
        }
        for (size_t i = 0; i < robots.size(); i++) {
            unsigned long long int path = getRobotPath(robots[i]);
            result += path;
        }
        return result;
    }
};

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "Incorrect number of arguments, expected: 2\n";
        return 1;
    }
    ifstream ifs(argv[1]);
    if (!ifs) {
        cout << "Unable to read file " << argv[1] << "\n";
        return 1;
    }
    vector<Region> regions = {Region{}};
    string line;
    while (getline(ifs, line)) {
        if (line.size() == 0)
            regions.push_back(Region{});
        else {
            regions.back().addRow(line);
        }
    }
    
    unsigned long long int result = 1;
    for (size_t i = 0; i < regions.size(); i++) {
        unsigned long long int r = regions[i].calcDistances();
        result *= r;
        cout << i << " " << r << "\n";
        regions[i].print();
    }
    cout << result << "\n";
    return 0;
}
