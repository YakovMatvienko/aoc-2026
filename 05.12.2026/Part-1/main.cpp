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

using Command = string;
enum class CommandTypes {
    Append,
    Multiply,
    Divide,
    Octal,
    Replace,
    Backspace
};

struct ButtonCommand {
    CommandTypes type;
    Command argument;
};

int ParseInput(const string& path, vector<ButtonCommand>& commands) {
    ifstream file(path);
    if (!file.good()) {
        return -1;
    }
    string line;
    while (getline(file, line)) {
        int previousCommandOffset = 0;
        int beginCommand = line.find('[', previousCommandOffset);
        while (beginCommand != string::npos) {

            int endCommand = line.find(']', beginCommand);

            string newCommand = line.substr(beginCommand + 1, endCommand - beginCommand - 1);
            CommandTypes commandType = CommandTypes::Append;
            if (newCommand[0] == '*') {
                commandType = CommandTypes::Multiply;
            }
            else if (newCommand[0] == '/') {
                commandType = CommandTypes::Divide;
            }
            else if (newCommand[0] == 'o') {
                commandType = CommandTypes::Octal;
            }
            else if (newCommand[0] == 'b') {
                commandType = CommandTypes::Backspace;
            }
            else if (newCommand.find("->") != string::npos) {
                commandType = CommandTypes::Replace;
            }

            commands.push_back({ commandType, newCommand });
            previousCommandOffset = endCommand + 1;
            beginCommand = line.find('[', previousCommandOffset);
        }
    }

    return 0;
}

void ExecuteOct(string& currentValue) {
    stringstream ss;
    ss << oct << stoi(currentValue);
    currentValue = ss.str();
}

void ExecuteBksp(string& currentValue) {
    int digitalValue = stoi(currentValue);
    int newValue = digitalValue / 10;
    currentValue = to_string(newValue);
}

void ExecuteMul(string& currentValue, Command& command) {
    string numberSubstr(command.begin() + 1, command.end());

    int multiplier = stoi(numberSubstr);
    int currentNumber = stoi(currentValue);
    currentNumber *= multiplier;
    currentValue = to_string(currentNumber);
}

void ExecuteDiv(string& currentValue, Command& command) {
    string numberSubstr(command.begin() + 1, command.end());

    int multiplier = stoi(numberSubstr);
    int currentNumber = stoi(currentValue);
    currentNumber /= multiplier;
    currentValue = to_string(currentNumber);
}

void ExecuteReplace(string& currentValue, Command& command) {
    int replaceCommandPos = command.find("->");
    string digitToReplace = string(command.begin(), command.begin() + replaceCommandPos);
    string replacementDigit = string(command.begin() + replaceCommandPos + 2, command.end());

    std::string::size_type n = 0;
    while ((n = currentValue.find(digitToReplace, n)) != std::string::npos)
    {
        currentValue.replace(n, digitToReplace.size(), replacementDigit);
        n += replacementDigit.size();
    }
}

void ExecuteAppend(string& currentValue, Command& command) {
    int currentNumber = stoi(currentValue);
    currentNumber *= 10;
    currentNumber += stoi(command);
    currentValue = to_string(currentNumber);
}

int ExecutreFollowingSequence(vector<ButtonCommand>& commands, vector<int>& sequence) {
    string result = "0";
    for (int i = 0; i < sequence.size(); i++) {
        auto& command = commands[sequence[i]];
        string tempResult = result;
        switch (command.type) {
            case CommandTypes::Append: {
                ExecuteAppend(tempResult, command.argument);
                break;
            };
            case CommandTypes::Multiply: {
                ExecuteMul(tempResult, command.argument);
                break;
            };
            case CommandTypes::Divide: {
                ExecuteDiv(tempResult, command.argument);
                break;
            };
            case CommandTypes::Octal: {
                ExecuteOct(tempResult);
                break;
            };
            case CommandTypes::Replace: {
                ExecuteReplace(tempResult, command.argument);
                break;
            };
            case CommandTypes::Backspace: {
                ExecuteBksp(tempResult);
                break;
            };
        }
    }
    return stoi(result);
}

vector<vector<int>> PartialPermutations(int n, int k) {
    vector<vector<int>> result;
    vector<int> current;

    function<void(int)> backtrack = [&](int remaining) {
        if (!current.empty()) {
            result.push_back(current);
        }

        if (remaining == 0) {
            return;
        }

        for (int i = 0; i <= n; ++i) {
            current.push_back(i);
            backtrack(remaining - 1);
            current.pop_back();
        }
    };

    if (n >= 0 && k > 0) {
        backtrack(k);
    }

    return result;
}

int ExecuteAllThreeButtonCommands(vector<ButtonCommand>& commands) {
    auto possiblePermutations = PartialPermutations(commands.size() - 1, 3);

    set<int> distinctNumbers;
    for (auto& command : possiblePermutations) {
        int obtainedNumber = ExecutreFollowingSequence(commands, command);
        distinctNumbers.insert(obtainedNumber);
    }

    return accumulate(distinctNumbers.begin(), distinctNumbers.end(), 0);
}

int main() {
    vector<ButtonCommand> commands;
    if (ParseInput("input.txt", commands)) {
        return -1;
    }
    int result = ExecuteAllThreeButtonCommands(commands);
    cout << result << endl;
    return 0;
}