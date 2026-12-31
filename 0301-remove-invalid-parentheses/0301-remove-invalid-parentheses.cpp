#include <vector>
#include <string>
#include <queue>
#include <unordered_set>
#include <tuple>

class Solution {
public:
    std::vector<std::string> removeInvalidParentheses(std::string s) {
        int leftRem = 0, rightRem = 0;
        for (char ch : s) {
            if (ch == '(') {
                ++leftRem;
            } else if (ch == ')') {
                if (leftRem > 0) {
                    --leftRem;
                } else {
                    ++rightRem;
                }
            }
        }

        if (leftRem == 0 && rightRem == 0) {
            return {s};
        }

        std::vector<std::string> result;
        std::unordered_set<std::string> visited;
        visited.insert(s);

        std::queue<std::tuple<std::string, int, int>> q;
        q.emplace(s, leftRem, rightRem);
        bool found = false;

        while (!q.empty()) {
            auto [curr, lRem, rRem] = q.front();
            q.pop();

            if (lRem == 0 && rRem == 0 && isValid(curr)) {
                result.push_back(curr);
                found = true;
            }

            if (found) {
                continue;
            }

            for (int i = 0; i < static_cast<int>(curr.size()); ++i) {
                char ch = curr[i];
                if (ch != '(' && ch != ')') continue;
                if (ch == '(' && lRem == 0) continue;
                if (ch == ')' && rRem == 0) continue;

                std::string next = curr.substr(0, i) + curr.substr(i + 1);
                if (visited.insert(next).second) {
                    if (ch == '(') {
                        q.emplace(next, lRem - 1, rRem);
                    } else {
                        q.emplace(next, lRem, rRem - 1);
                    }
                }
            }
        }

        return result;
    }

private:
    bool isValid(const std::string& s) {
        int balance = 0;
        for (char ch : s) {
            if (ch == '(') {
                ++balance;
            } else if (ch == ')') {
                --balance;
                if (balance < 0) return false;
            }
        }
        return balance == 0;
    }
};