#include <string>
#include <vector>

using namespace std;

class Solution {
public:
    string smallestSubsequence(string s) {
        vector<int> lastIndex(26, -1);
        vector<bool> inStack(26, false);
        int n = s.length();

        // 1. Record the last occurrence of each character
        for (int i = 0; i < n; ++i) {
            lastIndex[s[i] - 'a'] = i;
        }

        string st; // Using std::string directly as a stack

        // 2. Greedily build the lexicographically smallest subsequence
        for (int i = 0; i < n; ++i) {
            char c = s[i];
            int idx = c - 'a';

            // Skip if character is already in our current subsequence
            if (inStack[idx]) {
                continue;
            }

            // Pop larger characters if they appear again later in the string
            while (!st.empty() && st.back() > c && lastIndex[st.back() - 'a'] > i) {
                inStack[st.back() - 'a'] = false;
                st.pop_back();
            }

            st.push_back(c);
            inStack[idx] = true;
        }

        return st;
    }
};
