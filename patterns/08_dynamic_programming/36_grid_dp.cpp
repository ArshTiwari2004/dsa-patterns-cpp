/*
  Pattern 36: Grid DP
  (2D table)

  Use it when : Paths or best value on a grid, moving in fixed directions.
  Idea        : dp[r][c] comes from the top and the left (sometimes the diagonal).
  Watch out   : The first row and first column are base cases.

  Practice:
    62. Unique Paths (Medium)  https://leetcode.com/problems/unique-paths/
    64. Minimum Path Sum (Medium)  https://leetcode.com/problems/minimum-path-sum/
    221. Maximal Square (Medium)  https://leetcode.com/problems/maximal-square/
*/

#include <bits/stdc++.h>
using namespace std;

// Grid DP: dp[r][c] = answer for reaching (or starting from) cell (r, c).
// Usually it comes from the cell above and the cell on the left.

// Unique Paths: number of ways to reach each cell (only right and down moves)
int uniquePaths(int m, int n) {
    vector<vector<int>> dp(m, vector<int>(n, 1));         // first row and first column have 1 way
    for (int r = 1; r < m; r++)
        for (int c = 1; c < n; c++)
            dp[r][c] = dp[r - 1][c] + dp[r][c - 1];
    return dp[m - 1][n - 1];
}

// Minimum Path Sum: cheapest way to reach each cell
int minPathSum(vector<vector<int>>& g) {
    int m = g.size(), n = g[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0));
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (r == 0 && c == 0) dp[r][c] = g[r][c];
            else if (r == 0) dp[r][c] = dp[r][c - 1] + g[r][c];      // first row: only from the left
            else if (c == 0) dp[r][c] = dp[r - 1][c] + g[r][c];      // first column: only from above
            else dp[r][c] = min(dp[r - 1][c], dp[r][c - 1]) + g[r][c];
        }
    }
    return dp[m - 1][n - 1];
}

// Maximal Square: dp[r][c] = side of the biggest square that ENDS at (r, c)
// it depends on top, left and top-left. The smallest of the three decides.
int maximalSquare(vector<vector<char>>& g) {
    int m = g.size(), n = g[0].size(), best = 0;
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0)); // one extra row and column, so no boundary checks
    for (int r = 1; r <= m; r++)
        for (int c = 1; c <= n; c++)
            if (g[r - 1][c - 1] == '1') {
                dp[r][c] = 1 + min({dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1]});
                best = max(best, dp[r][c]);
            }
    return best * best;
}

int main() {
    cout << uniquePaths(3, 7) << "\n";                    // 28
    vector<vector<int>> g = {{1, 3, 1}, {1, 5, 1}, {4, 2, 1}};
    cout << minPathSum(g) << "\n";                        // 7
    vector<vector<char>> s = {{'1', '0', '1'}, {'1', '1', '1'}, {'1', '1', '1'}};
    cout << maximalSquare(s) << "\n";                     // 4
}
