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

using ParsedIds = unordered_map<int, int>;
using FlattenedIds = vector <pair<int, int>>;

int ParseInput(const string& path, ParsedIds& ids) {
    ifstream file(path);
    if (!file.good()) {
        return -1;
    }
    string line;
    while (getline(file, line)) {
        int id = stoi(line);
        ids[id]++;
    }

    return 0;
}

void FlattenParsedIds(const ParsedIds& parsed, FlattenedIds& flattened) {
    for (auto& id : parsed) {
        flattened.emplace_back(pair<int, int>(id.first, id.second));
    }
    sort(flattened.begin(), flattened.end(), [&](auto x, auto y) { return x.second > y.second;  });
}

long long MultiplyTop3Ids(FlattenedIds& flattened) {
    if (flattened.size() < 3) {
        return -1;
    }
    return flattened[0].first * flattened[1].first * flattened[2].first;
}

long long MultiplyBottom3Ids(FlattenedIds& flattened) {
    if (flattened.size() < 3) {
        return -1;
    }
    return flattened.rbegin()->first * (flattened.rbegin() + 1)->first * (flattened.rbegin() + 2)->first;
}

int main() {
    ParsedIds ids;
    if (ParseInput("input.txt", ids)) {
        return -1;
    }
    FlattenedIds flattened;
    FlattenParsedIds(ids, flattened);
    auto res = MultiplyBottom3Ids(flattened);
    cout << res << endl;
    return 0;
}