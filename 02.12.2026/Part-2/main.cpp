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

int GetTravelledDistance(const char point, int& currentPosition) {
    int result = 0;
    const string nonRepeatedColours = "roygbv";
    const int coloursCount = nonRepeatedColours.size();

    int found = nonRepeatedColours.find(point, currentPosition + 1);
    if (found == string::npos) {
        int rest = coloursCount - currentPosition;
        found = nonRepeatedColours.find(point);
        result += rest;
        result += found;
        currentPosition = found;
    }
    else {
        result += found - currentPosition;
        currentPosition = found;
    }
    return result;
}

int GetDistanceBetweenPoints(const char src, const char dst) {
    if (src == dst) {
        return 6;
    }
    const string nonRepeatedColours = "roygbv";
    const int coloursCount = nonRepeatedColours.size();

    int found = nonRepeatedColours.find(src);
    return GetTravelledDistance(dst, found);
}

int GetTravelledDistance(const Waypoints& waypoints) {
    int result = 0;
    int currentPosition = 0;

    for (const auto& nextPoint : waypoints) {
        result += GetTravelledDistance(nextPoint, currentPosition);
    }
    return result;
}

void RearrangeWay(Waypoints& way) {
    map<char, int> usedWaypoints;
    for (const auto& point : way) {
        usedWaypoints[point]++;
    }
    Waypoints newWay;
    char currentPoint = 'r';
    int currentPosition = 1;
    while (!usedWaypoints.empty()) {
        int maxLen = 0;
        char nextChar = 0;
        for (const auto& w : usedWaypoints) {
            int distance = GetDistanceBetweenPoints(currentPoint, w.first);
            if (distance > maxLen) {
                maxLen = distance;
                nextChar = w.first;
            }
        }

        currentPoint = nextChar;
        newWay += nextChar;
        usedWaypoints[nextChar]--;
        if (usedWaypoints[nextChar] == 0) {
            auto iter = usedWaypoints.find(nextChar);
            usedWaypoints.erase(iter);
        }
    }

    way = newWay;
}

int main() {
    Waypoints way;
    if (ParseInput("input.txt", way)) {
        return -1;
    }
    RearrangeWay(way);
    cout << GetTravelledDistance(way) << endl;
    return 0;
}