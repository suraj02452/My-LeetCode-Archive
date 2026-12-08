#include <vector>
#include <numeric>
#include <cmath>
#include <climits>

using namespace std;

class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        
        // Use 0LL so accumulate performs 64-bit addition
        long long total_sum = accumulate(nums.begin(), nums.end(), 0LL);
        long long left_sum = 0;
        
        long long min_diff = LLONG_MAX;
        int best_index = 0;
        
        for (int i = 0; i < n; ++i) {
            left_sum += nums[i];
            long long right_sum = total_sum - left_sum;
            
            long long left_avg = left_sum / (i + 1);
            
            // Handle the last index where the right subarray has 0 elements
            long long right_avg = (i == n - 1) ? 0 : right_sum / (n - i - 1);
            
            long long diff = abs(left_avg - right_avg);
            
            if (diff < min_diff) {
                min_diff = diff;
                best_index = i;
            }
        }
        
        return best_index;
    }
};
