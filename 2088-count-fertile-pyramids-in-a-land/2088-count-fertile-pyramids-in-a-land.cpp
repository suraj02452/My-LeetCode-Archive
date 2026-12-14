#include <vector>
#include <algorithm>
using namespace std;

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int ans = 0;

        // 1. Normal pyramids (apex at (r, c), expanding downward)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        for (int r = m - 1; r >= 0; --r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (r + 1 < m && c - 1 >= 0 && c + 1 < n) {
                        dp[r][c] = 1 + min({dp[r + 1][c - 1], dp[r + 1][c], dp[r + 1][c + 1]});
                    } else {
                        dp[r][c] = 1;
                    }
                    ans += max(0, dp[r][c] - 1);
                }
            }
        }

        // 2. Inverse pyramids (apex at (r, c), expanding upward)
        vector<vector<int>> inv(m, vector<int>(n, 0));
        for (int r = 0; r < m; ++r) {
            for (int c = 0; c < n; ++c) {
                if (grid[r][c] == 1) {
                    if (r - 1 >= 0 && c - 1 >= 0 && c + 1 < n) {
                        inv[r][c] = 1 + min({inv[r - 1][c - 1], inv[r - 1][c], inv[r - 1][c + 1]});
                    } else {
                        inv[r][c] = 1;
                    }
                    ans += max(0, inv[r][c] - 1);
                }
            }
        }

        return ans;
    }
};
