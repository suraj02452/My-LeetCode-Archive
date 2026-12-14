#include <string>
#include <vector>
#include <array>
#include <algorithm>

using namespace std;

class Solution {
    // Returns the smallest sorted string of digits (2..9) whose product is divisible by (c2, c3, c5, c7)
    string getMinDigits(int c2, int c3, int c5, int c7) {
        c2 = max(0, c2);
        c3 = max(0, c3);
        c5 = max(0, c5);
        c7 = max(0, c7);

        string res;
        res.append(c3 / 2, '9');
        c3 %= 2;

        res.append(c2 / 3, '8');
        c2 %= 3;

        res.append(c7, '7');

        if (c2 >= 1 && c3 >= 1) {
            res.push_back('6');
            c2 -= 1;
            c3 -= 1;
        }

        res.append(c5, '5');

        if (c2 == 2) {
            res.push_back('4');
            c2 = 0;
        }

        if (c3 == 1) res.push_back('3');
        if (c2 == 1) res.push_back('2');

        sort(res.begin(), res.end());
        return res;
    }

public:
    string smallestNumber(string num, long long t) {
        // Prime factor counts of t for {2, 3, 5, 7}
        int req2 = 0, req3 = 0, req5 = 0, req7 = 0;
        while (t % 2 == 0) { req2++; t /= 2; }
        while (t % 3 == 0) { req3++; t /= 3; }
        while (t % 5 == 0) { req5++; t /= 5; }
        while (t % 7 == 0) { req7++; t /= 7; }

        if (t > 1) return "-1";

        // Prime factor contributions of digits 0..9
        constexpr array<array<int, 4>, 10> digFactors = {{
            {0, 0, 0, 0}, // 0
            {0, 0, 0, 0}, // 1
            {1, 0, 0, 0}, // 2
            {0, 1, 0, 0}, // 3
            {2, 0, 0, 0}, // 4
            {0, 0, 1, 0}, // 5
            {1, 1, 0, 0}, // 6
            {0, 0, 0, 1}, // 7
            {3, 0, 0, 0}, // 8
            {0, 2, 0, 0}  // 9
        }};

        int n = num.size();
        // Prefix remaining factors needed before index i
        vector<array<int, 4>> rem(n + 1);
        rem[0] = {req2, req3, req5, req7};

        int firstZero = n;
        for (int i = 0; i < n; ++i) {
            if (num[i] == '0') {
                firstZero = i;
                break;
            }
            int d = num[i] - '0';
            for (int k = 0; k < 4; ++k) {
                rem[i + 1][k] = max(0, rem[i][k] - digFactors[d][k]);
            }
        }

        // Case 1: num itself is zero-free and already satisfies t
        if (firstZero == n && rem[n][0] == 0 && rem[n][1] == 0 && rem[n][2] == 0 && rem[n][3] == 0) {
            return num;
        }

        // Case 2: Keep prefix [0..i-1], increment num[i] to d, fill suffix [i+1..n-1]
        int startIdx = min(n - 1, firstZero);
        for (int i = startIdx; i >= 0; --i) {
            int curDigit = num[i] - '0';
            int suffixLen = n - 1 - i;

            for (int d = curDigit + 1; d <= 9; ++d) {
                int n2 = max(0, rem[i][0] - digFactors[d][0]);
                int n3 = max(0, rem[i][1] - digFactors[d][1]);
                int n5 = max(0, rem[i][2] - digFactors[d][2]);
                int n7 = max(0, rem[i][3] - digFactors[d][3]);

                string tail = getMinDigits(n2, n3, n5, n7);
                if ((int)tail.size() <= suffixLen) {
                    string ans = num.substr(0, i);
                    ans.push_back(char('0' + d));
                    ans.append(suffixLen - tail.size(), '1');
                    ans += tail;
                    return ans;
                }
            }
        }

        // Case 3: Answer needs more than n digits
        string tail = getMinDigits(req2, req3, req5, req7);
        int totalLen = max(n + 1, (int)tail.size());
        return string(totalLen - tail.size(), '1') + tail;
    }
};
