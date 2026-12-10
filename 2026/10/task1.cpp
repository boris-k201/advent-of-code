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
    unsigned int calcDistances() {
        vector<array<size_t, 2>> robots;
        deque<array<size_t, 2>> q;
        map<array<size_t, 2>, unsigned long long int> distances;
        array<size_t, 2> head, left, right, top, bottom;
        unsigned long long int result = 0;
        for (size_t y = 0; y < tiles.size(); y++) {
            for (size_t x = 0; x < tiles.front().size(); x++) {
                if (tiles[y][x] == TileType::Robot) {
                    robots.push_back(array<size_t, 2>{x, y});
                }
            }
        }
        for (size_t i = 0; i < robots.size(); i++) {
            q = { robots[i] };
            distances[robots[i]] = 0;
            while (tiles[q.back()[1]][q.back()[0]] != TileType::Shelter) {
                head = q.front();
                q.pop_front();
                left   = {head[0]-1, head[1]};
                right  = {head[0]+1, head[1]};
                top    = {head[0], head[1]-1};
                bottom = {head[0], head[1]+1};
                if (tiles[left[1]][left[0]] != TileType::Crystal && !distances.contains(left)) {
                    distances[left] = distances[head] + 1;
                    q.push_back(left);
                }
                if (tiles[right[1]][right[0]] != TileType::Crystal && !distances.contains(right)) {
                    distances[right] = distances[head] + 1;
                    q.push_back(right);
                }
                if (tiles[bottom[1]][bottom[0]] != TileType::Crystal && !distances.contains(bottom)) {
                    distances[bottom] = distances[head] + 1;
                    q.push_back(bottom);
                }
                if (tiles[top[1]][top[0]] != TileType::Crystal && !distances.contains(top)) {
                    distances[top] = distances[head] + 1;
                    q.push_back(top);
                }
            }
            result += distances[q.back()];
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
