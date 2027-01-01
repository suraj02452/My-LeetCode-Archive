#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        // Pad the array with 1s at both ends to handle boundary balloons
        vector<int> arr(n + 2, 1);
        for (int i = 0; i < n; ++i) {
            arr[i + 1] = nums[i];
        }
        
        // dp[left][right] stores the max coins obtained by bursting all balloons
        // strictly between indices left and right (i.e., open interval (left, right))
        vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));
        
        // len is the distance between left and right (at least 2 to have 1 balloon between them)
        for (int len = 2; len < n + 2; ++len) {
            for (int left = 0; left < n + 2 - len; ++left) {
                int right = left + len;
                
                // Try each balloon k strictly between left and right as the LAST to burst
                for (int k = left + 1; k < right; ++k) {
                    int coins = arr[left] * arr[k] * arr[right];
                    coins += dp[left][k] + dp[k][right];
                    dp[left][right] = max(dp[left][right], coins);
                }
            }
        }
        
        return dp[0][n + 1];
    }
};