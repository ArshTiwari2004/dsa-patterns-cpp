/*
  Pattern 40: LCS & Two-String DP
  (Longest Common Subsequence , Edit distance)

  Use it when : Compare, match or transform two strings.
  Idea        : dp[i][j] over prefixes. Match: take the diagonal. Else: best of insert, delete, replace.
  Watch out   : Is i an index or a prefix length? Pick one and stay with it.

  Practice:
    1143. Longest Common Subsequence (Medium)  https://leetcode.com/problems/longest-common-subsequence/
    72. Edit Distance (Medium)  https://leetcode.com/problems/edit-distance/
    115. Distinct Subsequences (Hard)  https://leetcode.com/problems/distinct-subsequences/
*/

#include <bits/stdc++.h>
using namespace std;

// DP on two strings: dp[i][j] = answer for the first i characters of a and the first j characters of b.
// The table is (n + 1) x (m + 1), because row 0 and column 0 mean "empty string".
// So character i of the string is a[i - 1]. This off-by-one is where most bugs come from.

// Longest Common Subsequence
int lcs(string& a, string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1] + 1;    // match: take it, go diagonal
            else dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);              // no match: drop one character
        }
    return dp[n][m];
}

// Edit Distance: minimum insert / delete / replace to convert a into b
int editDistance(string& a, string& b) {
    int n = a.size(), m = b.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));
    for (int i = 0; i <= n; i++) dp[i][0] = i;            // delete everything
    for (int j = 0; j <= m; j++) dp[0][j] = j;            // insert everything
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            if (a[i - 1] == b[j - 1]) dp[i][j] = dp[i - 1][j - 1];       // same character, no cost
            else dp[i][j] = 1 + min({dp[i - 1][j],        // delete from a
                                     dp[i][j - 1],        // insert into a
                                     dp[i - 1][j - 1]});  // replace
        }
    return dp[n][m];
}

// Distinct Subsequences: in how many ways does t appear inside s as a subsequence
int numDistinct(string& s, string& t) {
    int n = s.size(), m = t.size();
    vector<vector<unsigned long long>> dp(n + 1, vector<unsigned long long>(m + 1, 0));
    for (int i = 0; i <= n; i++) dp[i][0] = 1;            // empty t can be made in exactly 1 way
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            dp[i][j] = dp[i - 1][j];                                      // don't use s[i-1]
            if (s[i - 1] == t[j - 1]) dp[i][j] += dp[i - 1][j - 1];       // use it
        }
    return dp[n][m];
}

int main() {
    string a = "abcde", b = "ace";
    cout << lcs(a, b) << "\n";                // 3
    string c = "horse", d = "ros";
    cout << editDistance(c, d) << "\n";       // 3
    string s = "rabbbit", t = "rabbit";
    cout << numDistinct(s, t) << "\n";        // 3
}
