#include <queue>
#include <vector>

class MedianFinder {
    // Max-heap for the smaller half of numbers
    std::priority_queue<int> lower;
    // Min-heap for the larger half of numbers
    std::priority_queue<int, std::vector<int>, std::greater<int>> higher;

public:
    MedianFinder() {}

    void addNum(int num) {
        lower.push(num);

        // Ensure every element in lower is <= every element in higher
        if (!higher.empty() && lower.top() > higher.top()) {
            higher.push(lower.top());
            lower.pop();
        }

        // Balance sizes so lower has either equal size or 1 more element
        if (lower.size() > higher.size() + 1) {
            higher.push(lower.top());
            lower.pop();
        } else if (higher.size() > lower.size()) {
            lower.push(higher.top());
            higher.pop();
        }
    }

    double findMedian() {
        if (lower.size() > higher.size()) {
            return static_cast<double>(lower.top());
        }
        return (lower.top() + higher.top()) / 2.0;
    }
};