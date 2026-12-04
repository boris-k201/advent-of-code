#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cout << "incorrect number of arguments, expected: 2\n";
        return 1;
    }
    vector<vector<bool>> forest;
    ifstream in(argv[1]);
    string line;
    while (getline(in, line)) {
        forest.push_back(vector<bool>());
        for (int i = 0; i < line.size(); i++) {
            forest.rbegin()->push_back(line[i] == '#');
        }
    }

    int height = forest.size(), width = forest[0].size(), result = 0;

    for (int y = 0; y < height-1; y++)
        for (int x = 0; x < width-1; x++) 
            for (int i = 1; i < min(width-x, height-y); i++)
                for (int j = 0; j < min(x+1, height-y-i); j++) {
                    result += (forest[y][x] &&
                           forest[y+j][x+i] &&
                           forest[y+j+i][x+i-j] &&
                           forest[y+i][x-j]);
                    // cout << y << ", " << x << ", " << i << ", " << j << "\n";
                }
    cout << result << '\n';
    return 0;
}
