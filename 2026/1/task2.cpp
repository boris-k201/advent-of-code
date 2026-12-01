#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <set>
#include <array>
#include <vector>
#include <algorithm>

using namespace std;

int main(int argc, char* argv[]) {
    string fileName = "test2.txt";
    ifstream testFile(fileName);
    map <int, int> tc;
    if (!testFile.is_open()) {
        std::cout << "failed to open " << fileName << '\n';
        return 1;
    }
    vector<int> pop = {};
    string number;
    while (getline(testFile, number)) {
        int type = stoi(number);
        if (tc.contains(type))
            tc[type] += 1;
        else tc[type] = 1;
    }
    for (auto it = tc.begin(); it != tc.end(); it++) {
        if (all_of(pop.begin(), pop.end(), [&it](int a){return a != it->first;}))
            pop.push_back(it->first);
        if (pop.size() > 3) {
            if (tc[pop[0]] >= tc[pop[1]] && tc[pop[0]] >= tc[pop[2]] && tc[pop[0]] >= tc[pop[3]])
                pop.erase(pop.begin());
            else if (tc[pop[1]] >= tc[pop[0]] && tc[pop[1]] >= tc[pop[2]] && tc[pop[1]] >= tc[pop[3]])
                pop.erase(pop.begin()+1);
            else if (tc[pop[2]] >= tc[pop[0]] && tc[pop[2]] >= tc[pop[1]] && tc[pop[2]] >= tc[pop[3]])
                pop.erase(pop.begin()+2);
            else pop.erase(pop.begin()+3);
        }
    }
    cout << pop[0] << " * " << pop[1] << " * " << pop[2] << " = " << pop[0]*pop[1]*pop[2] << "\n";
    return 0;
}
