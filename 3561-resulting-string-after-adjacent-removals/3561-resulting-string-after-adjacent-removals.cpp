class Solution {
public:
    string resultingString(string s) {
        string res;
        for (char ch : s) {
            if (!res.empty()) {
                int diff = abs(res.back() - ch);
                if (diff == 1 || diff == 25) {
                    res.pop_back();
                    continue;
                }
            }
            res.push_back(ch);
        }
        return res;
    }
};
