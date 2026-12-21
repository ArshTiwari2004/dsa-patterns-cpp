/*
  Pattern 3: Sliding Window
  (Fixed window , Variable window)

  Use it when : A contiguous subarray or substring with a condition on what is inside.
  Idea        : Grow right. When the window breaks the rule, shrink left until it is valid again.
  Watch out   : Sum windows need non-negative numbers. With negatives, use prefix sums.

  Practice:
    3. Longest Substring Without Repeating Characters (Medium)  https://leetcode.com/problems/longest-substring-without-repeating-characters/
    424. Longest Repeating Character Replacement (Medium)  https://leetcode.com/problems/longest-repeating-character-replacement/
    76. Minimum Window Substring (Hard)  https://leetcode.com/problems/minimum-window-substring/
*/

#include <bits/stdc++.h>
using namespace std;

// Type 1: fixed size window (size k)
// add the new element, remove the one that went out
int maxSumOfSizeK(vector<int>& a, int k) {
    int sum = 0, best = INT_MIN;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        if (r >= k) sum -= a[r - k];          // element leaving the window
        if (r >= k - 1) best = max(best, sum);
    }
    return best;
}

// Type 2: variable window, LONGEST valid window
// expand right, while window is invalid shrink from left
int longestUniqueSubstring(string& s) {
    unordered_map<char, int> cnt;
    int l = 0, best = 0;
    for (int r = 0; r < (int)s.size(); r++) {
        cnt[s[r]]++;
        while (cnt[s[r]] > 1) {               // invalid: s[r] is repeated
            cnt[s[l]]--;
            l++;
        }
        best = max(best, r - l + 1);          // window [l..r] is valid here
    }
    return best;
}

// Type 3: variable window, SHORTEST valid window
// expand right, while window is valid record answer and shrink
// NOTE: works only when all numbers are positive
int minLenSumAtLeast(vector<int>& a, int target) {
    int l = 0, sum = 0, best = INT_MAX;
    for (int r = 0; r < (int)a.size(); r++) {
        sum += a[r];
        while (sum >= target) {
            best = min(best, r - l + 1);
            sum -= a[l];
            l++;
        }
    }
    return best == INT_MAX ? 0 : best;
}

int main() {
    vector<int> a = {2, 1, 5, 1, 3, 2};
    cout << maxSumOfSizeK(a, 3) << "\n";      // 9
    string s = "abcabcbb";
    cout << longestUniqueSubstring(s) << "\n"; // 3
    vector<int> b = {2, 3, 1, 2, 4, 3};
    cout << minLenSumAtLeast(b, 7) << "\n";   // 2
}
