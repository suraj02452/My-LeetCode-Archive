#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long low = 1, high = 2000000000LL;
        
        long long ab = std::lcm((long long)a, (long long)b);
        long long bc = std::lcm((long long)b, (long long)c);
        long long ac = std::lcm((long long)a, (long long)c);
        long long abc = std::lcm(ab, (long long)c);
        
        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long count = (mid / a) + (mid / b) + (mid / c)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            
            if (count < n) {
                low = mid + 1;
            } else {
                high = mid;
            }
        }
        
        return (int)low;
    }
};
