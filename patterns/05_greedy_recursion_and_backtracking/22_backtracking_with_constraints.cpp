/*
  Pattern 22: Backtracking: Constraint Search
  (Pruning , N-Queens)

  Use it when : Place or partition things under rules: boards, grids, strings.
  Idea        : Try a placement, check the rules early, cut dead branches.
  Watch out   : Validating only at the end instead of at every step.

  Practice:
    79. Word Search (Medium)  https://leetcode.com/problems/word-search/
    131. Palindrome Partitioning (Medium)  https://leetcode.com/problems/palindrome-partitioning/
    51. N-Queens (Hard)  https://leetcode.com/problems/n-queens/
*/

#include <bits/stdc++.h>
using namespace std;

// Same choose / explore / undo, but now there are rules.
// Check the rule BEFORE going deeper and stop early (pruning).

// 1) Word Search: DFS on the grid, mark the cell while it is in the current path
bool wordDfs(vector<vector<char>>& b, string& word, int r, int c, int idx) {
    if (idx == (int)word.size()) return true;
    if (r < 0 || c < 0 || r >= (int)b.size() || c >= (int)b[0].size()) return false;
    if (b[r][c] != word[idx]) return false;
    char saved = b[r][c];
    b[r][c] = '#';                            // choose (mark visited)
    bool found = wordDfs(b, word, r + 1, c, idx + 1) || wordDfs(b, word, r - 1, c, idx + 1) ||
                 wordDfs(b, word, r, c + 1, idx + 1) || wordDfs(b, word, r, c - 1, idx + 1);
    b[r][c] = saved;                          // undo
    return found;
}
bool exist(vector<vector<char>>& b, string word) {
    for (int r = 0; r < (int)b.size(); r++)
        for (int c = 0; c < (int)b[0].size(); c++)
            if (wordDfs(b, word, r, c, 0)) return true;
    return false;
}

// 2) N-Queens: put one queen in each row, remember which columns and diagonals are taken
// cells on the same "\" diagonal have the same (row - col), on "/" the same (row + col)
int n;
vector<bool> colUsed, diag1, diag2;
int solutions = 0;
void placeQueen(int row) {
    if (row == n) { solutions++; return; }
    for (int col = 0; col < n; col++) {
        if (colUsed[col] || diag1[row - col + n] || diag2[row + col]) continue;   // rule check
        colUsed[col] = diag1[row - col + n] = diag2[row + col] = true;
        placeQueen(row + 1);
        colUsed[col] = diag1[row - col + n] = diag2[row + col] = false;
    }
}
int totalNQueens(int size) {
    n = size; solutions = 0;
    colUsed.assign(n, false); diag1.assign(2 * n + 1, false); diag2.assign(2 * n + 1, false);
    placeQueen(0);
    return solutions;
}

int main() {
    vector<vector<char>> b = {{'A', 'B', 'C', 'E'}, {'S', 'F', 'C', 'S'}, {'A', 'D', 'E', 'E'}};
    cout << exist(b, "ABCCED") << " " << exist(b, "ABCB") << "\n";   // 1 0
    cout << totalNQueens(4) << " " << totalNQueens(8) << "\n";       // 2 92
}
