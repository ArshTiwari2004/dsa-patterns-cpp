/*
  Pattern 38: Unbounded Knapsack
  (Coin change)

  Use it when : Items can be reused any number of times.
  Idea        : Same table, forward loop. Coins outside counts combinations, amount outside counts permutations.
  Watch out   : Loop order changes what you are counting.

  Practice:
    322. Coin Change (Medium)  https://leetcode.com/problems/coin-change/
    518. Coin Change II (Medium)  https://leetcode.com/problems/coin-change-ii/
    279. Perfect Squares (Medium)  https://leetcode.com/problems/perfect-squares/
*/

#include <bits/stdc++.h>
using namespace std;

// Unbounded Knapsack: every item can be used ANY number of times.
// The code is the same as 0/1 knapsack in 1D, but the inner loop goes FORWARD.
// Going forward means dp[a - coin] may already include this coin, which is exactly what we want.
const int INF = 1e9;

// Coin Change: minimum number of coins to make the amount.  dp[a] = min coins for amount a
int coinChange(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, INF);
    dp[0] = 0;
    for (int a = 1; a <= amount; a++)
        for (int c : coins)
            if (c <= a && dp[a - c] != INF)
                dp[a] = min(dp[a], dp[a - c] + 1);
    return dp[amount] == INF ? -1 : dp[amount];
}

// Coin Change II: number of COMBINATIONS (1+2 and 2+1 are the same)
// coins in the OUTER loop
int countCombinations(vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;
    for (int c : coins)
        for (int a = c; a <= amount; a++)
            dp[a] += dp[a - c];
    return dp[amount];
}

// If you want PERMUTATIONS (1+2 and 2+1 are different), put the amount in the OUTER loop.
// Only the loop order changes, and it changes what you are counting.
int countPermutations(vector<int>& coins, int amount) {
    vector<long long> dp(amount + 1, 0);
    dp[0] = 1;
    for (int a = 1; a <= amount; a++)
        for (int c : coins)
            if (c <= a) dp[a] += dp[a - c];
    return dp[amount];
}

int main() {
    vector<int> coins = {1, 2, 5};
    cout << coinChange(coins, 11) << "\n";        // 3  (5 + 5 + 1)
    cout << countCombinations(coins, 5) << "\n";  // 4
    cout << countPermutations(coins, 5) << "\n";  // 9
}
