#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <numeric>
#include <map>
#include <set>
#include <tuple>
#include <array>
#include <ppl.h>
#include <windows.h>
#include <regex>
#include <queue>
#include <unordered_set>

/*

*/

using namespace std;

using Map = vector<string>;

int ParseInput(const string& path, Map& map) {
    ifstream file(path);
    if (!file.good()) {
        return -1;
    }
    string line;
    while (getline(file, line)) {
        map.push_back(line);
    }

    return 0;
}

long TopLeftSquarePoint(const Map& map, int i, int j) {
    long foundSquares = 0;
    int sideLength = 1;
    while (i + sideLength < map.size() && j + sideLength < map[i + sideLength].size()) {
        bool bottomLeft = map[i + sideLength][j] == '#';
        bool topRight = map[i][j + sideLength] == '#';
        bool bottomRight = map[i + sideLength][j + sideLength] == '#';
        if (bottomLeft && topRight && bottomRight) {
            foundSquares++;
        }
        sideLength++;
    }
    return foundSquares;
}

long CountSquaresInGrid(const Map& map) {
    long result = 0;

    for (size_t i = 0; i < map.size(); i++) {
        for (size_t j = 0; j < map[i].size(); j++) {
            if (map[i][j] == '.') {
                continue;
            }
            result += TopLeftSquarePoint(map, i, j);
        }
    }

    return result;
}

int main() {
    Map map;
    if (ParseInput("input.txt", map)) {
        return -1;
    }
    long result = CountSquaresInGrid(map);
    cout << result << endl;
    return 0;
}