/*
  Pattern 21: Backtracking: Subsets, Permutations, Combinations
  (Decision tree , Choose, explore, undo)

  Use it when : "Generate all..." with small n, roughly up to 20.
  Idea        : Choose, recurse, undo. Draw the decision tree first.
  Watch out   : Forgetting to undo, or saving a reference instead of a copy.

  Practice:
    78. Subsets (Medium)  https://leetcode.com/problems/subsets/
    46. Permutations (Medium)  https://leetcode.com/problems/permutations/
    39. Combination Sum (Medium)  https://leetcode.com/problems/combination-sum/
*/

#include <bits/stdc++.h>
using namespace std;

// Backtracking = choose, explore, undo.
// Draw the decision tree on paper first, the code is the same tree.

// 1) Subsets: for every element, take it or skip it
void subsetsHelper(vector<int>& nums, int i, vector<int>& cur, vector<vector<int>>& res) {
    if (i == (int)nums.size()) { res.push_back(cur); return; }
    cur.push_back(nums[i]);                   // choose
    subsetsHelper(nums, i + 1, cur, res);     // explore
    cur.pop_back();                           // undo
    subsetsHelper(nums, i + 1, cur, res);     // skip this element
}

// 2) Permutations: at every position try every number that is not used yet
void permuteHelper(vector<int>& nums, vector<bool>& used, vector<int>& cur, vector<vector<int>>& res) {
    if (cur.size() == nums.size()) { res.push_back(cur); return; }
    for (int i = 0; i < (int)nums.size(); i++) {
        if (used[i]) continue;
        used[i] = true; cur.push_back(nums[i]);
        permuteHelper(nums, used, cur, res);
        used[i] = false; cur.pop_back();
    }
}

// 3) Combination Sum: a number can be reused, so we pass i again (not i + 1)
// "start" stops us from making the same combination in a different order
void combHelper(vector<int>& c, int start, int remaining, vector<int>& cur, vector<vector<int>>& res) {
    if (remaining == 0) { res.push_back(cur); return; }
    for (int i = start; i < (int)c.size(); i++) {
        if (c[i] > remaining) continue;       // pruning
        cur.push_back(c[i]);
        combHelper(c, i, remaining - c[i], cur, res);
        cur.pop_back();
    }
}
// if each number can be used once      -> pass i + 1
// if the input has duplicates          -> sort first and add: if (i > start && c[i] == c[i-1]) continue;

int main() {
    vector<int> nums = {1, 2, 3}, cur;
    vector<vector<int>> res;
    subsetsHelper(nums, 0, cur, res);
    cout << res.size() << "\n";               // 8
    res.clear();
    vector<bool> used(3, false);
    permuteHelper(nums, used, cur, res);
    cout << res.size() << "\n";               // 6
    res.clear();
    vector<int> c = {2, 3, 6, 7};
    combHelper(c, 0, 7, cur, res);
    cout << res.size() << "\n";               // 2
}
