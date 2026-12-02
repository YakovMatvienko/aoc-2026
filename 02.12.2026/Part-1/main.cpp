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

using Waypoints = string;

int ParseInput(const string& path, Waypoints& way) {
    ifstream file(path);
    if (!file.good()) {
        return -1;
    }
    string line;
    while (getline(file, line)) {
        way = line;
    }

    return 0;
}

int GetTravelledDistance(const Waypoints& waypoints) {
    int result = 0;
    int currentPosition = 0;
    const string nonRepeatedColours = "roygbv";
    const int coloursCount = nonRepeatedColours.size();

    for (const auto& nextPoint : waypoints) {
        int found = nonRepeatedColours.find(nextPoint, currentPosition + 1);
        if (found == string::npos) {
            int rest = coloursCount - currentPosition;
            found = nonRepeatedColours.find(nextPoint);
            result += rest;
            result += found;
            currentPosition = found;
        }
        else {
            result += found - currentPosition;
            currentPosition = found;
        }

    }
    return result;
}

int main() {
    Waypoints way;
    if (ParseInput("input.txt", way)) {
        return -1;
    }
    cout << GetTravelledDistance(way) << endl;
    return 0;
}