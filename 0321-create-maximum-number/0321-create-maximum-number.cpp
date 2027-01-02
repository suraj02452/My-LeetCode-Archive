class Solution {
public:
    vector<int> maxNumber(vector<int>& nums1, vector<int>& nums2, int k) {
        int m = nums1.size(), n = nums2.size();
        vector<int> best;

        int start = max(0, k - n);
        int end = min(k, m);

        for (int len1 = start; len1 <= end; ++len1) {
            int len2 = k - len1;
            vector<int> sub1 = maxSubsequence(nums1, len1);
            vector<int> sub2 = maxSubsequence(nums2, len2);
            vector<int> candidate = merge(sub1, sub2);

            if (candidate > best) {
                best = move(candidate);
            }
        }

        return best;
    }

private:
    // Largest subsequence of length `len` preserving relative order
    vector<int> maxSubsequence(const vector<int>& nums, int len) {
        int toDrop = static_cast<int>(nums.size()) - len;
        vector<int> stack;
        stack.reserve(len);

        for (int num : nums) {
            while (!stack.empty() && toDrop > 0 && stack.back() < num) {
                stack.pop_back();
                --toDrop;
            }
            stack.push_back(num);
        }

        stack.resize(len);
        return stack;
    }

    // Lexicographically largest merge of two subsequences
    vector<int> merge(const vector<int>& a, const vector<int>& b) {
        vector<int> res;
        res.reserve(a.size() + b.size());
        int i = 0, j = 0, m = a.size(), n = b.size();

        while (i < m || j < n) {
            if (greaterSuffix(a, i, b, j)) {
                res.push_back(a[i++]);
            } else {
                res.push_back(b[j++]);
            }
        }

        return res;
    }

    bool greaterSuffix(const vector<int>& a, int i, const vector<int>& b, int j) {
        int m = a.size(), n = b.size();
        while (i < m && j < n && a[i] == b[j]) {
            ++i;
            ++j;
        }
        return j == n || (i < m && a[i] > b[j]);
    }
};