#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        // pref[i]: smallest index in t such that s[0..i-1] is a subsequence of t[0..pref[i]]
        vector<int> pref(n + 1, -1);
        pref[0] = -1;
        int j = 0;
        for (int i = 0; i < n; ++i) {
            while (j < m && t[j] != s[i]) {
                ++j;
            }
            if (j == m) break;
            pref[i + 1] = j;
            ++j;
        }

        if (pref[n] != -1) return true;

        // suff[i]: largest index in t such that s[i..n-1] is a subsequence of t[suff[i]..m-1]
        vector<int> suff(n + 1, m);
        suff[n] = m;
        j = m - 1;
        for (int i = n - 1; i >= 0; --i) {
            while (j >= 0 && t[j] != s[i]) {
                --j;
            }
            if (j < 0) break;
            suff[i] = j;
            --j;
        }

        if (suff[0] != m) return true;

        // Try replacing s[k] with any character matching some t[idx] where pref[k] < idx < suff[k + 1]
        for (int k = 0; k < n; ++k) {
            int leftEnd = (k == 0) ? -1 : pref[k];
            int rightStart = suff[k + 1];
            bool leftOk = (k == 0) || (pref[k] != -1);
            bool rightOk = (k + 1 == n) || (suff[k + 1] != m);

            if (leftOk && rightOk && leftEnd + 1 < rightStart) {
                return true;
            }
        }

        return false;
    }
};
