/*
  Pattern 42: Partition / Interval DP
  (Matrix Chain Multiplication (MCM))

  Use it when : Split a range at every possible point. Cost depends on the order of operations.
  Idea        : dp[i][j] = best over every split k between i and j. Ask: which one goes last?
  Watch out   : O(n^3). Iterate by interval length, short to long.

  Practice:
    1547. Minimum Cost to Cut a Stick (Hard)  https://leetcode.com/problems/minimum-cost-to-cut-a-stick/
    312. Burst Balloons (Hard)  https://leetcode.com/problems/burst-balloons/
    132. Palindrome Partitioning II (Hard)  https://leetcode.com/problems/palindrome-partitioning-ii/
*/

#include <bits/stdc++.h>
using namespace std;

// Partition DP (also called Interval DP or the MCM pattern).
// Signal: you have to break a range at some point, and you don't know which point is best,
// so try EVERY split point k and take the best.
//
//   dp[i][j] = best answer for the range i..j
//   for every k between i and j:
//       dp[i][j] = best of ( dp[i][k] + dp[k][j] + cost of this split )
//
// Fill by LENGTH of the range, small to big, because big ranges need the small ones. O(n^3).

// 1) Matrix Chain Multiplication: matrix i has size arr[i-1] x arr[i]
int matrixChain(vector<int>& arr) {
    int n = arr.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));         // dp[i][j] = min cost to multiply matrices i..j
    for (int len = 2; len < n; len++) {
        for (int i = 1; i + len - 1 < n; i++) {
            int j = i + len - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++)
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k + 1][j] + arr[i - 1] * arr[k] * arr[j]);
        }
    }
    return dp[1][n - 1];
}

// 2) Minimum Cost to Cut a Stick: add 0 and n to the cuts and sort.
// dp[i][j] = min cost to do all the cuts between cuts[i] and cuts[j]
int minCostCuts(int n, vector<int> cuts) {
    cuts.push_back(0); cuts.push_back(n);
    sort(cuts.begin(), cuts.end());
    int m = cuts.size();
    vector<vector<int>> dp(m, vector<int>(m, 0));
    for (int len = 2; len < m; len++) {
        for (int i = 0; i + len < m; i++) {
            int j = i + len;
            dp[i][j] = INT_MAX;
            for (int k = i + 1; k < j; k++)   // k = the cut we do FIRST in this piece
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j] + cuts[j] - cuts[i]);
        }
    }
    return dp[0][m - 1];
}

// 3) Burst Balloons: think about which balloon is burst LAST in the range, not first.
// If k is last, its neighbours at that time are the borders i and j.
int maxCoins(vector<int> a) {
    a.insert(a.begin(), 1); a.push_back(1);   // 1 on both sides
    int m = a.size();
    vector<vector<int>> dp(m, vector<int>(m, 0));
    for (int len = 2; len < m; len++)
        for (int i = 0; i + len < m; i++) {
            int j = i + len;
            for (int k = i + 1; k < j; k++)
                dp[i][j] = max(dp[i][j], dp[i][k] + dp[k][j] + a[i] * a[k] * a[j]);
        }
    return dp[0][m - 1];
}

int main() {
    vector<int> arr = {10, 20, 30, 40};
    cout << matrixChain(arr) << "\n";                 // 18000
    cout << minCostCuts(7, {1, 3, 4, 5}) << "\n";     // 16
    cout << maxCoins({3, 1, 5, 8}) << "\n";           // 167
}
