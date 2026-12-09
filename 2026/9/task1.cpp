#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <map>

using namespace std;

struct Tile {
    array<int, 4> sides = {0, 0, 0, 0};

    int count(int n) {
        int result = 0;
        for (size_t i = 0; i < sides.size(); i++)
            if (sides[i] == n) result += 1;
        return result;
    }

    void parse(char c) {
        if (c == '.')      sides = {0,0,0,0};
        else if (c == '|') sides = {1,-1,-1,1};
        else if (c == '-') sides = {-1,1,1,-1};
        else if (c == 'L') sides = {1,-1,1,-1};
        else if (c == 'J') sides = {1,1,-1,-1};
        else if (c == 'F') sides = {-1,-1,1,1};
        else if (c == '7') sides = {-1,1,-1,1};
        else if (c == '#') sides = {-1,-1,-1,-1};
    }

    bool update(int side, Tile *t) {
        if (sides[side] != 0 || t->sides[3-side] == 0) return false;
        sides[side] = t->sides[3-side];
        if (count(1) == 2) {
            for (size_t i = 0; i < sides.size(); i++)
                if (sides[i] == 0) sides[i] = -1;
        }
        else if (count(-1) == 2) {
            for (size_t i = 0; i < sides.size(); i++)
                if (sides[i] == 0) sides[i] = 1;
        }
        return true;
    }

    char getChar() {
        if (sides == array<int, 4>{-1,-1,-1,-1}) return '#';
        if (sides == array<int, 4>{1,-1,-1,1}) return '|';
        if (sides == array<int, 4>{-1,1,1,-1}) return '-';
        if (sides == array<int, 4>{1,-1,1,-1}) return 'L';
        if (sides == array<int, 4>{1,1,-1,-1}) return 'J';
        if (sides == array<int, 4>{-1,-1,1,1}) return 'F';
        if (sides == array<int, 4>{-1,1,-1,1}) return '7';
        return '.';
    }

    void testPrint() {
        cout << "(" << sides[0];
        for(size_t i = 1; i < sides.size(); i++)
            cout << " " << sides[i];
        cout << ");\t";
    }
};

int iterate(vector<vector<Tile>> &circuit) {
    bool result = false;
    Tile block = {{-1,-1,-1,-1}};
    for (size_t y = 0; y < circuit.size(); y++)
        for (size_t x = 0; x < circuit.front().size(); x++) {
            if (circuit[y][x].getChar() != '.')
                continue;
            Tile* top  = (y > 0 ? &circuit[y-1][x] : &block);
            Tile* left = (x > 0 ? &circuit[y][x-1] : &block);
            Tile* right = (x < circuit.front().size()-1 ? &circuit[y][x+1] : &block);
            Tile* bottom = (y < circuit.size()-1 ? &circuit[y+1][x] : &block);
            if (circuit[y][x].update(0, top))    result = true;
            if (circuit[y][x].update(1, left))   result = true;
            if (circuit[y][x].update(2, right))  result = true;
            if (circuit[y][x].update(3, bottom)) result = true;
        }
    return result;
}

unsigned long long int price(vector<vector<Tile>> &circuit) {
    unsigned long long int result = 0;
    map<char, unsigned long long int> prices = {{'|', 2}, {'-', 3}, {'F', 5}, {'7', 7}, {'L', 11}, {'J', 13}};
    for (size_t y = 0; y < circuit.size(); y++)
        for (size_t x = 0; x < circuit.front().size(); x++) {
            if (circuit[y][x].getChar() == '.' || circuit[y][x].getChar() == '#')
                continue;
            result += prices[circuit[y][x].getChar()] * (1 + y + x * 1000);
        }
    return result;
}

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
    vector<vector<Tile>> circuit;
    string line;
    while (getline(ifs, line)) {
        circuit.push_back(vector<Tile>(line.size()));
        for (size_t i = 0; i < line.size(); i++) {
            circuit.back()[i].parse(line[i]);
        }
    }

    for (size_t y = 0; y < circuit.size(); y++) {
        for (size_t x = 0; x < circuit.front().size(); x++) {
            cout << circuit[y][x].getChar();
        }
        cout << '\n';
    }
    
    cout << '\n';

    while (iterate(circuit));

    unsigned long long int result = price(circuit);

    for (size_t y = 0; y < circuit.size(); y++) {
        for (size_t x = 0; x < circuit.front().size(); x++) {
            cout << circuit[y][x].getChar();
        }
        cout << '\n';
    }
    cout << result << "\n";

    return 0;
}
