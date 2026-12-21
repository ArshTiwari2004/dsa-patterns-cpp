/*
  Pattern 9: Matrix Traversal
  (Boundary shrink , Direction vectors , Transpose + reverse)

  Use it when : Spiral, rotate, or row and column updates on a 2D grid.
  Idea        : Track four boundaries or a direction array. Check bounds before every step.
  Watch out   : Assuming the matrix is square.

  Practice:
    54. Spiral Matrix (Medium)  https://leetcode.com/problems/spiral-matrix/
    48. Rotate Image (Medium)  https://leetcode.com/problems/rotate-image/
    73. Set Matrix Zeroes (Medium)  https://leetcode.com/problems/set-matrix-zeroes/
*/

#include <bits/stdc++.h>
using namespace std;

// 4 directions, used in almost every grid question
int dr[4] = {-1, 0, 1, 0};
int dc[4] = {0, 1, 0, -1};
// for (int d = 0; d < 4; d++) { int nr = r + dr[d], nc = c + dc[d];
//     if (nr < 0 || nc < 0 || nr >= rows || nc >= cols) continue;  ... }

// Spiral order: keep 4 boundaries and shrink them after each side
vector<int> spiralOrder(vector<vector<int>>& m) {
    vector<int> res;
    int top = 0, bottom = m.size() - 1, left = 0, right = m[0].size() - 1;
    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; c++) res.push_back(m[top][c]);
        top++;
        for (int r = top; r <= bottom; r++) res.push_back(m[r][right]);
        right--;
        if (top <= bottom) {                  // check again, matrix may not be square
            for (int c = right; c >= left; c--) res.push_back(m[bottom][c]);
            bottom--;
        }
        if (left <= right) {
            for (int r = bottom; r >= top; r--) res.push_back(m[r][left]);
            left++;
        }
    }
    return res;
}

// Rotate 90 degrees clockwise in place = transpose + reverse every row
void rotate90(vector<vector<int>>& m) {
    int n = m.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) swap(m[i][j], m[j][i]);
    for (auto& row : m) reverse(row.begin(), row.end());
}

int main() {
    vector<vector<int>> m = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    for (int x : spiralOrder(m)) cout << x << " ";   // 1 2 3 6 9 8 7 4 5
    cout << "\n";
    rotate90(m);
    cout << m[0][0] << " " << m[0][2] << "\n";       // 7 1
}
