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

using BarCode = string;

int ParseInput(const string& path, vector<BarCode>& codes) {
    ifstream file(path);
    if (!file.good()) {
        return -1;
    }
    string line;
    while (getline(file, line)) {
        codes.push_back(line);
    }

    return 0;
}

bool CanRecreateCode(BarCode& code, int size) {
    string suspectedPattern = code.substr(0, size);
    for (int pos = size; pos < code.size(); pos += size) {
        string chunk = code.substr(pos, size);
        for (int i = 0; i < chunk.size(); i++) {
            if (chunk[i] == '?') {
                continue;
            }
            if (suspectedPattern[i] == '?') {
                suspectedPattern[i] = chunk[i];
            }
            else if (suspectedPattern[i] != chunk[i]) {
                return false;
            }
        }
    }
    return true;
}

int InstructionsNeededForCode(BarCode& code) {
    for (int instructions = 1; instructions < code.size(); instructions++) {
        if (CanRecreateCode(code, instructions)) {
            return instructions;
        }
    }
    return code.size();
}

int InstructionsNeededForAllCodes(vector<BarCode>& codes) {
    int result = 0;
    for_each(codes.begin(), codes.end(), [&](auto& code) { result += InstructionsNeededForCode(code); });
    return result;
}

int InstructionsNeededForMergedCode(vector<BarCode>& codes) {
    BarCode merged;
    for_each(codes.begin(), codes.end(), [&](auto& code) { merged += code; });
    return InstructionsNeededForCode(merged);
}

int main() {
    vector<BarCode> codes;
    if (ParseInput("input.txt", codes)) {
        return -1;
    }
    int result = InstructionsNeededForMergedCode(codes);
    cout << result << endl;
    return 0;
}