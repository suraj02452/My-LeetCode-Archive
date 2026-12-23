#include <vector>
#include <algorithm>
#include <climits>

using namespace std;

class Solution {
public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        if (n <= 1 || k == 0) {
            return 0;
        }

        // Optimization: If k >= n / 2, we can make unlimited transactions
        if (k >= n / 2) {
            int maxProfit = 0;
            for (int i = 1; i < n; ++i) {
                if (prices[i] > prices[i - 1]) {
                    maxProfit += prices[i] - prices[i - 1];
                }
            }
            return maxProfit;
        }

        // buy[t]: max profit after buying the t-th stock
        // sell[t]: max profit after selling the t-th stock
        vector<int> buy(k + 1, INT_MIN);
        vector<int> sell(k + 1, 0);

        for (int price : prices) {
            for (int t = 1; t <= k; ++t) {
                // Keep previous buy state, or buy today using profit from (t-1)th sell
                buy[t] = max(buy[t], sell[t - 1] - price);
                // Keep previous sell state, or sell today from t-th buy
                sell[t] = max(sell[t], buy[t] + price);
            }
        }

        return sell[k];
    }
};
