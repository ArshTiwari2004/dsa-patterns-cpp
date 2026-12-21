/*
  Pattern 11: Binary Search on Answer
  (Monotonic predicate , can(x))

  Use it when : "Minimum speed / capacity / days such that..." The answer lies in a numeric range.
  Idea        : Write can(x). If it flips from false to true exactly once, binary search on x.
  Watch out   : The hard part is can(x), not the search.

  Practice:
    875. Koko Eating Bananas (Medium)  https://leetcode.com/problems/koko-eating-bananas/
    1011. Capacity To Ship Packages Within D Days (Medium)  https://leetcode.com/problems/capacity-to-ship-packages-within-d-days/
    410. Split Array Largest Sum (Hard)  https://leetcode.com/problems/split-array-largest-sum/
*/

#include <bits/stdc++.h>
using namespace std;

// Use when the question asks "minimum X such that ..." or "maximum X such that ..."
// Steps:
//   1. find the range of possible answers [lo, hi]
//   2. write can(x): is x good enough?
//   3. if x works then x+1 also works (monotonic) -> binary search for the first x that works

// Koko Eating Bananas: minimum speed to finish all piles in h hours
bool canFinish(vector<int>& piles, int h, int speed) {
    long long hours = 0;
    for (int p : piles) hours += (p + speed - 1) / speed;   // ceil(p / speed)
    return hours <= h;
}

int minEatingSpeed(vector<int>& piles, int h) {
    int lo = 1, hi = *max_element(piles.begin(), piles.end());
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (canFinish(piles, h, mid)) hi = mid;   // mid works, try smaller
        else lo = mid + 1;                        // mid fails, need bigger
    }
    return lo;
}

// For "maximum X such that can(X)" the loop changes a little:
//   while (lo < hi) {
//       int mid = lo + (hi - lo + 1) / 2;   // +1 so we don't get stuck
//       if (can(mid)) lo = mid;
//       else hi = mid - 1;
//   }

int main() {
    vector<int> piles = {3, 6, 7, 11};
    cout << minEatingSpeed(piles, 8) << "\n";     // 4
}
