#include <vector>
#include <utility>

using namespace std;

class Solution {
private:
    void merge(vector<pair<int, int>>& arr, int left, int mid, int right, vector<int>& counts) {
        vector<pair<int, int>> temp(right - left + 1);
        int i = left;       // Pointer for left half
        int j = mid + 1;    // Pointer for right half
        int k = 0;          // Pointer for temp array
        int rightCount = 0; // Number of elements from right half smaller than current left element

        while (i <= mid && j <= right) {
            if (arr[j].first < arr[i].first) {
                // Element on the right is smaller; it will jump ahead of arr[i]
                rightCount++;
                temp[k++] = arr[j++];
            } else {
                // All rightCount elements seen so far are smaller than arr[i]
                counts[arr[i].second] += rightCount;
                temp[k++] = arr[i++];
            }
        }

        // Remaining elements in the left half are larger than all rightCount elements
        while (i <= mid) {
            counts[arr[i].second] += rightCount;
            temp[k++] = arr[i++];
        }

        // Remaining elements in the right half
        while (j <= right) {
            temp[k++] = arr[j++];
        }

        // Copy sorted elements back into original array
        for (int p = 0; p < k; ++p) {
            arr[left + p] = temp[p];
        }
    }

    void mergeSort(vector<pair<int, int>>& arr, int left, int right, vector<int>& counts) {
        if (left >= right) return;
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, counts);
        mergeSort(arr, mid + 1, right, counts);
        merge(arr, left, mid, right, counts);
    }

public:
    vector<int> countSmaller(vector<int>& nums) {
        int n = nums.size();
        vector<int> counts(n, 0);
        vector<pair<int, int>> arr(n);

        for (int i = 0; i < n; ++i) {
            arr[i] = {nums[i], i};
        }

        mergeSort(arr, 0, n - 1, counts);
        return counts;
    }
};