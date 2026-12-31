#include <vector>
#include <string>
#include <unordered_set>
#include <algorithm>

class Solution {
public:
    std::vector<std::string> findAllConcatenatedWordsInADict(std::vector<std::string>& words) {
        std::sort(words.begin(), words.end(), [](const std::string& a, const std::string& b) {
            return a.size() < b.size();
        });

        std::unordered_set<std::string> seen;
        seen.reserve(words.size());
        std::vector<std::string> result;

        for (const std::string& word : words) {
            if (word.empty()) continue;
            if (canForm(word, seen)) {
                result.push_back(word);
            }
            seen.insert(word);
        }

        return result;
    }

private:
    bool canForm(const std::string& word, const std::unordered_set<std::string>& seen) {
        if (seen.empty()) return false;

        int n = static_cast<int>(word.size());
        std::vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (dp[j] && seen.find(word.substr(j, i - j)) != seen.end()) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};