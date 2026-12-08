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
#include <ranges>

/*

*/

using namespace std;

using LightConnections = map<int, set<int>>;

vector<string> split(string& s, const string& delimiter) {
    vector<string> tokens;
    size_t pos = 0;
    string token;
    while ((pos = s.find(delimiter)) != string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);

    return tokens;
}

int ParseInput(const string& path, LightConnections& connections) {
    ifstream file(path);
    if (!file.good()) {
        return -1;
    }
    string line;
    while (getline(file, line)) {
        int id = stoi(line.substr(0, line.find('-')));
        set<int> connection;
        string connectionSubstr = line.substr(line.find('-') + 1);
        auto splitConnections = split(connectionSubstr, ",");
        for (auto& s : splitConnections) {
            int connectionId = stoi(s);
            connections[connectionId].insert(id);
            connection.insert(stoi(s));
        }

        connections[id].insert(connection.begin(), connection.end());
    }

    return 0;
}

int FindMiddleLight(LightConnections& connections) {
    LightConnections lightsWithFourAdjacent;
    copy_if(connections.begin(), connections.end(), inserter(lightsWithFourAdjacent, lightsWithFourAdjacent.end()), [&](auto v) { return v.second.size() == 4; });
    if (lightsWithFourAdjacent.size() == 1) {
        return lightsWithFourAdjacent.begin()->first;
    }

    LightConnections edges;
    set_difference(connections.begin(), connections.end(), lightsWithFourAdjacent.begin(), lightsWithFourAdjacent.end(), inserter(edges, edges.end()));

    for (auto& light: lightsWithFourAdjacent) {
        for (auto it = light.second.begin(); it != light.second.end(); ) {
            if (edges.find(*it) != edges.end()) {
                it = light.second.erase(it);
            }
            else {
                ++it;
            }
        }
    }
    return FindMiddleLight(lightsWithFourAdjacent);
}

int main() {
    LightConnections connections;
    if (ParseInput("input.txt", connections)) {
        return -1;
    }
    int result = FindMiddleLight(connections);
    cout << result << endl;
    return 0;
}