#include <string>
#include <vector>
#include <cctype>

using namespace std;

class Solution {
private:
    // Memoization table: dp[i][j][diff + 1000]
    // 0 = unvisited, 1 = true, -1 = false
    int dp[41][41][2005];

    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        int n1 = s1.size(), n2 = s2.size();
        
        // Base case: reached the end of both strings
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        
        if (dp[i][j][diff + 1000] != 0) {
            return dp[i][j][diff + 1000] == 1;
        }
        
        bool res = false;
        
        // Case 1: s1[i] is a digit -> try all possible numeric splits (1 to 3 digits)
        if (i < n1 && isdigit(s1[i])) {
            int val = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + val, s1, s2)) {
                    res = true;
                    break;
                }
            }
        }
        // Case 2: s2[j] is a digit -> try all possible numeric splits (1 to 3 digits)
        else if (j < n2 && isdigit(s2[j])) {
            int val = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                val = val * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - val, s1, s2)) {
                    res = true;
                    break;
                }
            }
        }
        // Case 3: diff > 0 and s2[j] is a letter -> consume 1 wildcard from s1
        else if (diff > 0) {
            if (j < n2) {
                res = dfs(i, j + 1, diff - 1, s1, s2);
            }
        }
        // Case 4: diff < 0 and s1[i] is a letter -> consume 1 wildcard from s2
        else if (diff < 0) {
            if (i < n1) {
                res = dfs(i + 1, j, diff + 1, s1, s2);
            }
        }
        // Case 5: diff == 0 and both s1[i] & s2[j] are letters -> must match
        else {
            if (i < n1 && j < n2 && s1[i] == s2[j]) {
                res = dfs(i + 1, j + 1, 0, s1, s2);
            }
        }
        
        dp[i][j][diff + 1000] = res ? 1 : -1;
        return res;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(dp, 0, sizeof(dp));
        return dfs(0, 0, 0, s1, s2);
    }
};
