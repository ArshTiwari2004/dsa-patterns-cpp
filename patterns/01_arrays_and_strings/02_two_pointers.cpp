/*
  Pattern 2: Two Pointers
  (Opposite ends , Same direction)

  Use it when : Sorted input, a pair or triplet, or in-place compaction.
  Idea        : Two indices. Sorted order tells you which one is safe to move.
  Watch out   : Moving a pointer without knowing why the skipped pairs cannot win.

  Practice:
    125. Valid Palindrome (Easy)  https://leetcode.com/problems/valid-palindrome/
    15. 3Sum (Medium)  https://leetcode.com/problems/3sum/
    11. Container With Most Water (Medium)  https://leetcode.com/problems/container-with-most-water/
*/

#include <bits/stdc++.h>
using namespace std;

// Type 1: opposite ends (array must be sorted)
// sum too small -> move left forward, sum too big -> move right back
bool pairWithSum(vector<int>& a, int target) {
    int l = 0, r = a.size() - 1;
    while (l < r) {
        int sum = a[l] + a[r];
        if (sum == target) return true;
        if (sum < target) l++;
        else r--;
    }
    return false;
}

// Type 2: same direction (slow = where to write, fast = what we are reading)
// example: remove duplicates from a sorted array in place
int removeDuplicates(vector<int>& a) {
    if (a.empty()) return 0;
    int slow = 0;
    for (int fast = 1; fast < (int)a.size(); fast++) {
        if (a[fast] != a[slow]) {
            slow++;
            a[slow] = a[fast];
        }
    }
    return slow + 1;                          // new length
}

// 3Sum = sort + fix one number + opposite ends on the rest
vector<vector<int>> threeSum(vector<int> a) {
    sort(a.begin(), a.end());
    vector<vector<int>> res;
    int n = a.size();
    for (int i = 0; i < n - 2; i++) {
        if (i > 0 && a[i] == a[i - 1]) continue;          // skip same first number
        int l = i + 1, r = n - 1;
        while (l < r) {
            int sum = a[i] + a[l] + a[r];
            if (sum == 0) {
                res.push_back({a[i], a[l], a[r]});
                l++; r--;
                while (l < r && a[l] == a[l - 1]) l++;    // skip duplicates
            } else if (sum < 0) l++;
            else r--;
        }
    }
    return res;
}

int main() {
    vector<int> a = {1, 2, 4, 7, 11};
    cout << pairWithSum(a, 9) << "\n";                    // 1
    vector<int> b = {1, 1, 2, 2, 3};
    cout << removeDuplicates(b) << "\n";                  // 3
    cout << threeSum({-1, 0, 1, 2, -1, -4}).size() << "\n"; // 2
}
