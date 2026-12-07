#include <string>

using namespace std;

class Solution {
public:
    int minimumBuckets(string hamsters) {
        int buckets = 0;
        int n = hamsters.length();
        
        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                // 1. Greedy choice: place bucket to the right if possible
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    buckets++;
                    // Skip i + 1 (bucket) and i + 2 (already fed); loop adds +1 more
                    i += 2; 
                } 
                // 2. Fallback: place bucket to the left if possible
                else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    buckets++;
                } 
                // 3. Trapped hamster
                else {
                    return -1;
                }
            }
        }
        
        return buckets;
    }
};
