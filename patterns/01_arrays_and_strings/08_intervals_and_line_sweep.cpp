/*
  Pattern 8: Intervals & Line Sweep
  (Sort by start or end , Sweep line (events))

  Use it when : Ranges that overlap, conflict, or need merging or counting.
  Idea        : Sort, then compare each interval with the current one. For counts, sweep +1 / -1 events.
  Watch out   : Do touching endpoints overlap? Decide before coding.

  Practice:
    56. Merge Intervals (Medium)  https://leetcode.com/problems/merge-intervals/
    435. Non-overlapping Intervals (Medium)  https://leetcode.com/problems/non-overlapping-intervals/
    1094. Car Pooling (Medium)  https://leetcode.com/problems/car-pooling/
*/

#include <bits/stdc++.h>
using namespace std;

// 1) Merge overlapping intervals: sort by start, compare with the last merged one
vector<vector<int>> mergeIntervals(vector<vector<int>> a) {
    sort(a.begin(), a.end());
    vector<vector<int>> res;
    for (auto& cur : a) {
        if (res.empty() || cur[0] > res.back()[1]) res.push_back(cur);   // no overlap
        else res.back()[1] = max(res.back()[1], cur[1]);                 // overlap, extend
    }
    return res;
}

// 2) Minimum removals so nothing overlaps: sort by END, greedily keep the one that ends first
int eraseOverlap(vector<vector<int>> a) {
    sort(a.begin(), a.end(), [](auto& x, auto& y) { return x[1] < y[1]; });
    int removed = 0, lastEnd = INT_MIN;
    for (auto& cur : a) {
        if (cur[0] >= lastEnd) lastEnd = cur[1];   // keep it
        else removed++;
    }
    return removed;
}

// 3) Line sweep: max number of intervals active at the same time
// +1 at start, -1 at end, sort the events, keep a running count
int maxOverlap(vector<vector<int>>& a) {
    vector<pair<int, int>> events;
    for (auto& x : a) {
        events.push_back({x[0], +1});
        events.push_back({x[1], -1});         // -1 sorts before +1 at same time, so [1,3] and [3,5] don't overlap
    }
    sort(events.begin(), events.end());
    int cur = 0, best = 0;
    for (auto& e : events) {
        cur += e.second;
        best = max(best, cur);
    }
    return best;
}

int main() {
    cout << mergeIntervals({{1, 3}, {2, 6}, {8, 10}, {15, 18}}).size() << "\n"; // 3
    cout << eraseOverlap({{1, 2}, {2, 3}, {3, 4}, {1, 3}}) << "\n";             // 1
    vector<vector<int>> m = {{0, 30}, {5, 10}, {15, 20}};
    cout << maxOverlap(m) << "\n";                                              // 2
}
