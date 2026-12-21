/*
  Pattern 35: 1D DP
  (Memoization , Tabulation)

  Use it when : The answer at i depends on a few earlier answers. Count ways or best value.
  Idea        : Say what dp[i] means in one sentence, then write the transition.
  Watch out   : Drawing a table before defining the state.

  Practice:
    70. Climbing Stairs (Easy)  https://leetcode.com/problems/climbing-stairs/
    198. House Robber (Medium)  https://leetcode.com/problems/house-robber/
    139. Word Break (Medium)  https://leetcode.com/problems/word-break/
*/

#include <bits/stdc++.h>
using namespace std;

// DP steps (same for every DP question):
//   1. say in ONE line what dp[i] means
//   2. write the transition (how dp[i] comes from the smaller ones)
//   3. base cases
//   4. order of filling
// Every DP can be written in 2 ways: memoization (top down) and tabulation (bottom up).

// House Robber: dp[i] = max money from the first i houses
// transition: skip house i -> dp[i-1],  rob house i -> dp[i-2] + money

// WAY 1: memoization = recursion + remember the answers
int robMemo(vector<int>& a, int i, vector<int>& memo) {
    if (i < 0) return 0;
    if (memo[i] != -1) return memo[i];        // already solved
    return memo[i] = max(robMemo(a, i - 1, memo), robMemo(a, i - 2, memo) + a[i]);
}

// WAY 2: tabulation = fill the table from small to big
int robTab(vector<int>& a) {
    int n = a.size();
    vector<int> dp(n + 1, 0);                 // dp[0] = 0 houses = 0 money
    dp[1] = a[0];
    for (int i = 2; i <= n; i++)
        dp[i] = max(dp[i - 1], dp[i - 2] + a[i - 1]);
    return dp[n];
}

// WAY 3: space optimised. dp[i] needs only the last two values, so keep two variables.
int robSpace(vector<int>& a) {
    int prev2 = 0, prev1 = 0;
    for (int x : a) {
        int cur = max(prev1, prev2 + x);
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

// Climbing Stairs: ways[i] = ways[i-1] + ways[i-2]   (same shape as fibonacci)
int climbStairs(int n) {
    int prev2 = 1, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        int cur = prev1 + prev2;
        prev2 = prev1;
        prev1 = cur;
    }
    return prev1;
}

// Word Break: dp[i] = can the first i characters be broken into dictionary words?
bool wordBreak(string s, vector<string>& dict) {
    unordered_set<string> words(dict.begin(), dict.end());
    int n = s.size();
    vector<bool> dp(n + 1, false);
    dp[0] = true;                             // empty string
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i; j++)
            if (dp[j] && words.count(s.substr(j, i - j))) { dp[i] = true; break; }
    return dp[n];
}

int main() {
    vector<int> a = {2, 7, 9, 3, 1};
    vector<int> memo(a.size(), -1);
    cout << robMemo(a, a.size() - 1, memo) << " " << robTab(a) << " " << robSpace(a) << "\n"; // 12 12 12
    cout << climbStairs(5) << "\n";           // 8
    vector<string> d = {"leet", "code"};
    cout << wordBreak("leetcode", d) << "\n"; // 1
}
