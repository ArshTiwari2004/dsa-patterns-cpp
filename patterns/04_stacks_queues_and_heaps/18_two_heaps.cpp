/*
  Pattern 18: Two Heaps
  (Max-heap + min-heap)

  Use it when : A running median, or balancing a lower half against an upper half.
  Idea        : Max-heap for the small half, min-heap for the large half. Keep sizes within one.
  Watch out   : Skipping the rebalance after an insert or removal.

  Practice:
    295. Find Median from Data Stream (Hard)  https://leetcode.com/problems/find-median-from-data-stream/
    480. Sliding Window Median (Hard)  https://leetcode.com/problems/sliding-window-median/
    502. IPO (Hard)  https://leetcode.com/problems/ipo/
*/

#include <bits/stdc++.h>
using namespace std;

// Split the numbers into two halves:
//   small half -> max heap (so we can see the biggest of the small ones)
//   large half -> min heap (so we can see the smallest of the big ones)
// Median is always at the tops.
class MedianFinder {
    priority_queue<int> small;                                   // max heap
    priority_queue<int, vector<int>, greater<int>> large;        // min heap
public:
    void addNum(int x) {
        small.push(x);
        large.push(small.top()); small.pop();     // move the biggest of small to large, keeps order right
        if (large.size() > small.size()) {        // balance: small can have at most 1 extra
            small.push(large.top()); large.pop();
        }
    }
    double findMedian() {
        if (small.size() > large.size()) return small.top();
        return (small.top() + large.top()) / 2.0;
    }
};

// Same two-heap idea in IPO:
//   min heap by capital (projects we can't afford yet)
//   max heap by profit  (projects we can afford) -> always pick the most profitable one
int maximizeCapital(int k, int w, vector<int>& profits, vector<int>& capital) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> locked;
    for (int i = 0; i < (int)profits.size(); i++) locked.push({capital[i], profits[i]});
    priority_queue<int> canDo;
    while (k--) {
        while (!locked.empty() && locked.top().first <= w) {
            canDo.push(locked.top().second);
            locked.pop();
        }
        if (canDo.empty()) break;
        w += canDo.top(); canDo.pop();
    }
    return w;
}

int main() {
    MedianFinder mf;
    mf.addNum(1); mf.addNum(2);
    cout << mf.findMedian() << "\n";              // 1.5
    mf.addNum(3);
    cout << mf.findMedian() << "\n";              // 2
    vector<int> p = {1, 2, 3}, c = {0, 1, 1};
    cout << maximizeCapital(2, 0, p, c) << "\n";  // 4
}
