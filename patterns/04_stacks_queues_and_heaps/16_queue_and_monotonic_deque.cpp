/*
  Pattern 16: Queue & Monotonic Deque
  (Monotonic queue)

  Use it when : Max or min of every window, or the shortest subarray with a sum bound.
  Idea        : Keep candidates in order. Drop dominated ones from the back, expired ones from the front.
  Watch out   : Forgetting to evict indices that have left the window.

  Practice:
    239. Sliding Window Maximum (Hard)  https://leetcode.com/problems/sliding-window-maximum/
    1438. Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit (Medium)  https://leetcode.com/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/
    862. Shortest Subarray with Sum at Least K (Hard)  https://leetcode.com/problems/shortest-subarray-with-sum-at-least-k/
*/

#include <bits/stdc++.h>
using namespace std;

// queue  = first in first out  (push, front, pop)
// deque  = can push and pop from both sides (push_back, pop_back, push_front, pop_front)

// 1) Sliding Window Maximum with a monotonic deque
// deque keeps indices, values go in decreasing order, so front is always the max
vector<int> slidingWindowMax(vector<int>& a, int k) {
    deque<int> dq;
    vector<int> res;
    for (int i = 0; i < (int)a.size(); i++) {
        if (!dq.empty() && dq.front() <= i - k) dq.pop_front();       // front went out of the window
        while (!dq.empty() && a[dq.back()] <= a[i]) dq.pop_back();    // smaller ones can never be max now
        dq.push_back(i);
        if (i >= k - 1) res.push_back(a[dq.front()]);
    }
    return res;
}
// sliding window minimum -> change <= to >= in the while loop

// 2) Longest subarray where (max - min) <= limit
// one deque for max, one for min, shrink from left when the window breaks
int longestSubarray(vector<int>& a, int limit) {
    deque<int> mx, mn;
    int l = 0, best = 0;
    for (int r = 0; r < (int)a.size(); r++) {
        while (!mx.empty() && a[mx.back()] <= a[r]) mx.pop_back();
        while (!mn.empty() && a[mn.back()] >= a[r]) mn.pop_back();
        mx.push_back(r); mn.push_back(r);
        while (a[mx.front()] - a[mn.front()] > limit) {
            l++;
            if (mx.front() < l) mx.pop_front();
            if (mn.front() < l) mn.pop_front();
        }
        best = max(best, r - l + 1);
    }
    return best;
}

int main() {
    vector<int> a = {1, 3, -1, -3, 5, 3, 6, 7};
    for (int x : slidingWindowMax(a, 3)) cout << x << " ";   // 3 3 5 5 6 7
    cout << "\n";
    vector<int> b = {8, 2, 4, 7};
    cout << longestSubarray(b, 4) << "\n";                   // 2
}
