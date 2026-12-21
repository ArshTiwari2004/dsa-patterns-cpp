/*
  Pattern 39: Longest Increasing Subsequence
  (O(n^2) DP , Patience sorting + binary search)

  Use it when : The longest increasing chain, not necessarily contiguous.
  Idea        : dp[i] = best chain ending at i. For O(n log n), keep the smallest tail per length.
  Watch out   : The tails array is not the actual subsequence.

  Practice:
    300. Longest Increasing Subsequence (Medium)  https://leetcode.com/problems/longest-increasing-subsequence/
    673. Number of Longest Increasing Subsequence (Medium)  https://leetcode.com/problems/number-of-longest-increasing-subsequence/
    354. Russian Doll Envelopes (Hard)  https://leetcode.com/problems/russian-doll-envelopes/
*/

#include <bits/stdc++.h>
using namespace std;

// Longest Increasing Subsequence (not continuous, but the order stays)

// WAY 1: O(n^2) DP.  dp[i] = length of the LIS that ENDS at index i
int lisDP(vector<int>& a) {
    int n = a.size(), best = 0;
    vector<int> dp(n, 1);                     // every element alone is a LIS of length 1
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++)
            if (a[j] < a[i]) dp[i] = max(dp[i], dp[j] + 1);   // put a[i] after a[j]
        best = max(best, dp[i]);
    }
    return best;
}

// WAY 2: O(n log n) with binary search.
// tails[k] = the smallest possible last element of an increasing subsequence of length k + 1
// for every x: if it is bigger than everything, extend. Otherwise replace the first element >= x.
// NOTE: tails is NOT the real subsequence, only its size is correct.
int lisBinarySearch(vector<int>& a) {
    vector<int> tails;
    for (int x : a) {
        auto it = lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    return tails.size();
}
// non-decreasing (equal allowed) -> use upper_bound instead of lower_bound

// Number of LIS: keep one more array, cnt[i] = how many LIS end at i
int countLIS(vector<int>& a) {
    int n = a.size(), best = 0, ans = 0;
    vector<int> len(n, 1), cnt(n, 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            if (a[j] >= a[i]) continue;
            if (len[j] + 1 > len[i]) { len[i] = len[j] + 1; cnt[i] = cnt[j]; }
            else if (len[j] + 1 == len[i]) cnt[i] += cnt[j];
        }
        best = max(best, len[i]);
    }
    for (int i = 0; i < n; i++) if (len[i] == best) ans += cnt[i];
    return ans;
}

int main() {
    vector<int> a = {10, 9, 2, 5, 3, 7, 101, 18};
    cout << lisDP(a) << " " << lisBinarySearch(a) << "\n";    // 4 4
    vector<int> b = {1, 3, 5, 4, 7};
    cout << countLIS(b) << "\n";                              // 2
}
