/*
  Pattern 10: Binary Search
  (Lower bound , Upper bound , Rotated array)

  Use it when : Sorted or partly sorted data, and you need O(log n).
  Idea        : Every comparison must safely throw away half of the search space.
  Watch out   : Mixing [lo, hi] and [lo, hi) conventions. That is where off-by-one bugs come from.

  Practice:
    704. Binary Search (Easy)  https://leetcode.com/problems/binary-search/
    33. Search in Rotated Sorted Array (Medium)  https://leetcode.com/problems/search-in-rotated-sorted-array/
    34. Find First and Last Position of Element in Sorted Array (Medium)  https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
*/

#include <bits/stdc++.h>
using namespace std;

// 1) classic: find target, return index or -1
int binarySearch(vector<int>& a, int target) {
    int lo = 0, hi = a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;         // avoids overflow of (lo + hi)
        if (a[mid] == target) return mid;
        if (a[mid] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}

// 2) lower bound: first index where a[i] >= target (a.size() if none)
// this one template solves most variations
int lowerBound(vector<int>& a, int target) {
    int lo = 0, hi = a.size();                // hi is one past the end
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] >= target) hi = mid;       // mid could be the answer, keep it
        else lo = mid + 1;
    }
    return lo;
}
// upper bound: first index where a[i] > target  -> same code with (a[mid] > target)
// first position of x = lowerBound(x), last position of x = lowerBound(x + 1) - 1
// STL: lower_bound(a.begin(), a.end(), x) - a.begin()

// 3) rotated sorted array: one half is always sorted, check if target is inside it
int searchRotated(vector<int>& a, int target) {
    int lo = 0, hi = a.size() - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] == target) return mid;
        if (a[lo] <= a[mid]) {                // left half is sorted
            if (a[lo] <= target && target < a[mid]) hi = mid - 1;
            else lo = mid + 1;
        } else {                              // right half is sorted
            if (a[mid] < target && target <= a[hi]) lo = mid + 1;
            else hi = mid - 1;
        }
    }
    return -1;
}

int main() {
    vector<int> a = {1, 3, 5, 5, 5, 8};
    cout << binarySearch(a, 8) << "\n";                       // 5
    cout << lowerBound(a, 5) << " " << lowerBound(a, 6) - 1 << "\n"; // 2 4
    vector<int> b = {4, 5, 6, 7, 0, 1, 2};
    cout << searchRotated(b, 0) << "\n";                      // 4
}
