/*
  Pattern 45: Bitmask DP
  (Subset as bits)

  Use it when : n is at most about 20, and the state is "which items are used".
  Idea        : Encode the used set as bits. dp[mask] is the best for that set.
  Watch out   : 2^n states. Check n before you commit.

  Practice:
    698. Partition to K Equal Sum Subsets (Medium)  https://leetcode.com/problems/partition-to-k-equal-sum-subsets/
    847. Shortest Path Visiting All Nodes (Hard)  https://leetcode.com/problems/shortest-path-visiting-all-nodes/
    1986. Minimum Number of Work Sessions to Finish the Tasks (Medium)  https://leetcode.com/problems/minimum-number-of-work-sessions-to-finish-the-tasks/
*/

#include <bits/stdc++.h>
using namespace std;

// Bitmask DP: use it when n is small (up to about 20) and the state is "which items are used".
// A mask is just an integer. Bit i is 1 if item i is used.
//   is item i used?      mask & (1 << i)
//   mark item i used     mask | (1 << i)
//   all n items used     mask == (1 << n) - 1
//   number of masks      1 << n          (that's why n has to be small)

// 1) Travelling Salesman: visit every city once and come back, minimum cost.
// dp[mask][i] = min cost to have visited the cities in mask, standing at city i now
int tsp(vector<vector<int>>& dist) {
    int n = dist.size(), FULL = (1 << n) - 1;
    const int INF = 1e9;
    vector<vector<int>> dp(1 << n, vector<int>(n, INF));
    dp[1][0] = 0;                             // start at city 0, only city 0 is visited
    for (int mask = 1; mask <= FULL; mask++) {
        for (int i = 0; i < n; i++) {
            if (!(mask & (1 << i)) || dp[mask][i] == INF) continue;
            for (int j = 0; j < n; j++) {
                if (mask & (1 << j)) continue;            // j is already visited
                int next = mask | (1 << j);
                dp[next][j] = min(dp[next][j], dp[mask][i] + dist[i][j]);
            }
        }
    }
    int best = INF;
    for (int i = 0; i < n; i++) best = min(best, dp[FULL][i] + dist[i][0]);
    return best;
}

// 2) Partition to K Equal Sum Subsets
// dp[mask] = sum inside the bucket we are filling right now, after using the numbers in mask
// (-1 = this mask can't be reached). When a bucket reaches target, the % makes it 0 again.
bool canPartitionKSubsets(vector<int>& a, int k) {
    int total = 0, n = a.size();
    for (int x : a) total += x;
    if (total % k != 0) return false;
    int target = total / k;
    vector<int> dp(1 << n, -1);
    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] == -1) continue;
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) continue;
            if (dp[mask] + a[i] > target) continue;       // doesn't fit in the current bucket
            dp[mask | (1 << i)] = (dp[mask] + a[i]) % target;
        }
    }
    return dp[(1 << n) - 1] == 0;
}

int main() {
    vector<vector<int>> d = {{0, 10, 15, 20}, {10, 0, 35, 25}, {15, 35, 0, 30}, {20, 25, 30, 0}};
    cout << tsp(d) << "\n";                               // 80
    vector<int> a = {4, 3, 2, 3, 5, 2, 1};
    cout << canPartitionKSubsets(a, 4) << "\n";           // 1
}
