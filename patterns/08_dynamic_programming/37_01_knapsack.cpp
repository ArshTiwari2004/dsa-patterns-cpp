/*
  Pattern 37: 0/1 Knapsack
  (Subset sum)

  Use it when : Pick or skip each item once, under a sum or capacity limit.
  Idea        : dp[sum] = reachable or best. Loop the capacity backwards so items are not reused.
  Watch out   : A forward loop silently turns it into unbounded knapsack.

  Practice:
    416. Partition Equal Subset Sum (Medium)  https://leetcode.com/problems/partition-equal-subset-sum/
    494. Target Sum (Medium)  https://leetcode.com/problems/target-sum/
    474. Ones and Zeroes (Medium)  https://leetcode.com/problems/ones-and-zeroes/
*/

#include <bits/stdc++.h>
using namespace std;

// 0/1 Knapsack: every item can be taken at most ONCE.
// For each item there are 2 choices: take it or leave it.

// Classic version (2D): dp[i][w] = best value using the first i items with capacity w
int knapsack2D(vector<int>& wt, vector<int>& val, int W) {
    int n = wt.size();
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i - 1][w];                                  // leave item i
            if (wt[i - 1] <= w)                                       // take item i (if it fits)
                dp[i][w] = max(dp[i][w], dp[i - 1][w - wt[i - 1]] + val[i - 1]);
        }
    }
    return dp[n][W];
}

// Same thing in 1D. IMPORTANT: loop the capacity BACKWARDS.
// Going backwards means dp[w - wt] is still the old row, so the item is not used twice.
int knapsack1D(vector<int>& wt, vector<int>& val, int W) {
    vector<int> dp(W + 1, 0);
    for (int i = 0; i < (int)wt.size(); i++)
        for (int w = W; w >= wt[i]; w--)
            dp[w] = max(dp[w], dp[w - wt[i]] + val[i]);
    return dp[W];
}

// Subset Sum: can we pick some numbers that add up to target?   dp[s] = is sum s possible
bool subsetSum(vector<int>& a, int target) {
    vector<bool> dp(target + 1, false);
    dp[0] = true;
    for (int x : a)
        for (int s = target; s >= x; s--)
            if (dp[s - x]) dp[s] = true;
    return dp[target];
}
// Partition Equal Subset Sum = subsetSum(nums, total / 2), when total is even

// Count subsets with a given sum: same loop, just add the ways
int countSubsets(vector<int>& a, int target) {
    vector<int> dp(target + 1, 0);
    dp[0] = 1;
    for (int x : a)
        for (int s = target; s >= x; s--)
            dp[s] += dp[s - x];
    return dp[target];
}
// Target Sum: (sum of plus part) = (total + target) / 2, then countSubsets

int main() {
    vector<int> wt = {1, 3, 4, 5}, val = {1, 4, 5, 7};
    cout << knapsack2D(wt, val, 7) << " " << knapsack1D(wt, val, 7) << "\n";  // 9 9
    vector<int> a = {1, 5, 11, 5};
    cout << subsetSum(a, 11) << "\n";         // 1
    vector<int> b = {1, 1, 1, 1, 1};
    cout << countSubsets(b, 4) << "\n";       // 5  (Target Sum with target = 3)
}
