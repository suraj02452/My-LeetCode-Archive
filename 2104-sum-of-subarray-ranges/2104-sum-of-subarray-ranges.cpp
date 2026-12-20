#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long sumMax = 0, sumMin = 0;
        stack<int> st;

        // 1. Sum of subarray minimums
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] >= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? (mid + 1) : (mid - st.top());
                int right = i - mid;
                sumMin += 1LL * nums[mid] * left * right;
            }
            st.push(i);
        }

        while (!st.empty()) st.pop();

        // 2. Sum of subarray maximums
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] <= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? (mid + 1) : (mid - st.top());
                int right = i - mid;
                sumMax += 1LL * nums[mid] * left * right;
            }
            st.push(i);
        }

        return sumMax - sumMin;
    }
};
