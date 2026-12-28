#include <algorithm>
#include <set>
#include <utility>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> getSkyline(std::vector<std::vector<int>>& buildings) {
        std::vector<std::pair<int, int>> events;
        events.reserve(buildings.size() * 2);

        for (const auto& b : buildings) {
            int left = b[0];
            int right = b[1];
            int height = b[2];
            events.emplace_back(left, -height);   // Building starts
            events.emplace_back(right, height);   // Building ends
        }

        std::sort(events.begin(), events.end());

        std::multiset<int> heights = {0};
        int prevMax = 0;
        std::vector<std::vector<int>> result;

        for (const auto& [x, h] : events) {
            if (h < 0) {
                heights.insert(-h);
            } else {
                auto it = heights.find(h);
                if (it != heights.end()) {
                    heights.erase(it);
                }
            }

            int currMax = *heights.rbegin();
            if (currMax != prevMax) {
                result.push_back({x, currMax});
                prevMax = currMax;
            }
        }

        return result;
    }
};