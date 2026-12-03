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
using Coordinates = pair<int, int>;
using DeltaCoords = pair<int, int>;
using Square = set<Coordinates>;
using UniqueSquares = set<Square>;

UniqueSquares squares;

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

bool SecondPairOfPointsFound(Map& map, DeltaCoords& lineOneDelta, Coordinates& potentialPointThree) {
    try {
        char pointThree = map.at(potentialPointThree.first).at(potentialPointThree.second);
        if (pointThree == '#') {
            char potentialPointFour = map.at(potentialPointThree.first + lineOneDelta.first).at(potentialPointThree.second + lineOneDelta.second);
            if (potentialPointFour == '#') {
                return true;
            }
        }
    }
    catch (out_of_range& e) {}
    return false;
}

int DistanceBetweenPoints(Coordinates& a, Coordinates& b) {
    return (int)sqrt((a.first - b.first) * (a.first - b.first) + (a.second - b.second) * (a.second - b.second));
}

void TryBuildingUniqueSquare(Map& map, Coordinates& pointOne, Coordinates& pointTwo, Coordinates& pointThree, Coordinates& pointFour, DeltaCoords lineOneDelta) {
    if (SecondPairOfPointsFound(map, lineOneDelta, pointThree)) {
        Square newSquare{
            pointOne,
            pointTwo,
            pointThree,
            pointFour
        };
        if (newSquare.size() != 4) {
            return;
        }
        int ad = DistanceBetweenPoints(pointOne, pointFour);
        int bc = DistanceBetweenPoints(pointTwo, pointThree);
        if (ad == bc) {
            squares.insert(newSquare);
        }

    }
}

void TopLeftSquarePoint(Map& map, int i, int j) {
    long foundSquares = 0;
    Coordinates pointOne{ i, j };
    bool pointTwoFound = false;
    for (int ii = i; ii < map.size(); ii++) {
        for (int jj = 0; jj < map[ii].size(); jj++) {
            if (ii == i && jj == j) {
                continue;
            }
            if (map[ii][jj] == '.') {
                continue;
            }
            Coordinates pointTwo = { ii, jj };
            DeltaCoords lineOneDelta = { ii - pointOne.first, jj - pointOne.second };
            Coordinates pointThree = { i + lineOneDelta.second, j + lineOneDelta.first };
            Coordinates pointFour = { pointThree.first + lineOneDelta.first, pointThree.second + lineOneDelta.second };

            TryBuildingUniqueSquare(map, pointOne, pointTwo, pointThree, pointFour, lineOneDelta);
            if (j + lineOneDelta.first == j - lineOneDelta.first) {
                continue;
            }
            pointThree = { i + lineOneDelta.second, j - lineOneDelta.first };
            pointFour = { pointThree.first + lineOneDelta.first, pointThree.second + lineOneDelta.second };
            TryBuildingUniqueSquare(map, pointOne, pointTwo, pointThree, pointFour, lineOneDelta);
        }
    }
}

void CountSquaresInGrid(Map& map) {
    for (size_t i = 0; i < map.size(); i++) {
        for (size_t j = 0; j < map[i].size(); j++) {
            if (map[i][j] == '.') {
                continue;
            }
            TopLeftSquarePoint(map, i, j);
        }
    }
}

int main() {
    Map map;
    if (ParseInput("input.txt", map)) {
        return -1;
    }
    CountSquaresInGrid(map);
    cout << squares.size() << endl;
    return 0;
}