#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <array>
#include <map>
#include <set>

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

void print (vector<vector<Tile>> &circuit) {
    for (size_t y = 0; y < circuit.size(); y++) {
        for (size_t x = 0; x < circuit.front().size(); x++) {
            cout << circuit[y][x].getChar();
        }
        cout << '\n';
    }
    cout << '\n';
}

array<size_t, 2> make_choice(vector<vector<Tile>> &circuit) {
    for (size_t y = 0; y < circuit.size(); y++) {
        for (size_t x = 0; x < circuit.front().size(); x++) {
            if (circuit[y][x].count(0) > 0 && circuit[y][x].count(0) < 4) {
                for (size_t i = 0; i < 4; i++) {
                    if (circuit[y][x].sides[i] == 0) {
                        circuit[y][x].sides[i] = 1;
                        break;
                    }
                }
                if (circuit[y][x].count(1) == 2) {
                    for (size_t i = 0; i < circuit[y][x].sides.size(); i++)
                        if (circuit[y][x].sides[i] == 0) circuit[y][x].sides[i] = -1;
                }
                else if (circuit[y][x].count(-1) == 2) {
                    for (size_t i = 0; i < circuit[y][x].sides.size(); i++)
                        if (circuit[y][x].sides[i] == 0) circuit[y][x].sides[i] = 1;
                }

                return {x, y};
            }
        }
    }
    return {0, 0};
}

bool contains_cycles(vector<vector<Tile>> &circuit) {
    set<array<size_t, 2>> visited = {}, cycle = {};
    for (size_t y = 0; y < circuit.size(); y++) {
        for (size_t x = 0; x < circuit.front().size(); x++) {
            if (visited.contains(array<size_t, 2>{x, y}) || circuit[y][x].getChar()=='.' || circuit[y][x].getChar()=='#')
                continue;
            cycle.clear();
            size_t dx=0, dy=0;
            while (!cycle.contains(array<size_t, 2>{x+dx,y+dy}) && circuit[y+dy][x+dx].getChar() != '.') {
                cycle.insert(array<size_t, 2>{x+dx,y+dy});
                if      (circuit[y+dy][x+dx].sides[0] > 0 && !cycle.contains(array<size_t, 2>{x+dx, y+dy-1})) dy -= 1;
                else if (circuit[y+dy][x+dx].sides[1] > 0 && !cycle.contains(array<size_t, 2>{x+dx-1, y+dy})) dx -= 1;
                else if (circuit[y+dy][x+dx].sides[2] > 0 && !cycle.contains(array<size_t, 2>{x+dx+1, y+dy})) dx += 1;
                else if (circuit[y+dy][x+dx].sides[3] > 0 && !cycle.contains(array<size_t, 2>{x+dx, y+dy+1})) dy += 1;
            }
            if (cycle.contains(array<size_t, 2>{x+dx, y+dy}))
                return true;
            visited.merge(cycle);
        }
    }
    return false;
}

bool one_big_cycle(vector<vector<Tile>> &circuit) {
    unsigned long long int non_traces = 0;
    for (size_t y = 0; y < circuit.size(); y++) {
        for (size_t x = 0; x < circuit.front().size(); x++) {
            if (circuit[y][x].getChar()=='.')
                return false;
            if (circuit[y][x].getChar()=='#') {
                non_traces += 1;
            }
        }
    }
    set<array<size_t, 2>> cycle = {};
    for (size_t y = 0; y < circuit.size(); y++) {
        for (size_t x = 0; x < circuit.front().size(); x++) {
            if (circuit[y][x].getChar()=='.' || circuit[y][x].getChar()=='#')
                continue;
            cycle.clear();
            size_t dx=0, dy=0;
            while (!cycle.contains(array<size_t, 2>{x+dx,y+dy})) {
                cycle.insert(array<size_t, 2>{x+dx,y+dy});
                if      (circuit[y+dy][x+dx].sides[0] > 0 && !cycle.contains(array<size_t, 2>{x+dx, y+dy-1})) dy -= 1;
                else if (circuit[y+dy][x+dx].sides[1] > 0 && !cycle.contains(array<size_t, 2>{x+dx-1, y+dy})) dx -= 1;
                else if (circuit[y+dy][x+dx].sides[2] > 0 && !cycle.contains(array<size_t, 2>{x+dx+1, y+dy})) dx += 1;
                else if (circuit[y+dy][x+dx].sides[3] > 0 && !cycle.contains(array<size_t, 2>{x+dx, y+dy+1})) dy += 1;
            }
            if (cycle.size() + non_traces == circuit.size() * circuit.front().size())
                return true;
            return false;
        }
    }
    return false;
    
}

void revert_choice(vector<array<size_t, 2>> &choices, vector<vector<vector<Tile>>> &states) {
    while (states.size() > 1 && choices.size() > 1 && states.back()[choices.back()[1]][choices.back()[0]].count(0) == 0) {
        choices.pop_back();
        states.pop_back();
    }
    array<size_t, 2> choice = choices.back();
    Tile t = states.back()[choice[1]][choice[0]];
    for (size_t i = 0; i < t.sides.size(); i++) {
        if (t.sides[i] == 0) {
            t.sides[i] = -1;
            break;
        }
    }
    choices.pop_back();
    states.back()[choice[1]][choice[0]] = t;
}

void solve(vector<vector<Tile>> &circuit) {
    vector<vector<vector<Tile>>> states = {circuit};
    vector<array<size_t, 2>> choices = {};
    while (true) {
        choices.push_back(make_choice(circuit));
        while (iterate(circuit));
        if (contains_cycles(circuit)) {
            if (one_big_cycle(circuit))
                return;
            revert_choice(choices, states);
            circuit = states.back();
        } else {
            states.push_back(circuit);
        }
    }
    return;
    // script:
    // 1. save state
    // 2. make choice
    // 3. iterate
    // 4. check if contains cycles
    // 4.1 if yes, check if not one cycle that covers the circuit
    // 4.1.1 if yes, finish
    // 4.1.2 if no, roll back and make different choice
    // 4.2 if no, continue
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

    // cout << one_big_cycle(circuit) << "\n";
    print(circuit);
    solve(circuit);
    print(circuit);

    unsigned long long int result = price(circuit);
    cout << result << "\n";

    return 0;
}
