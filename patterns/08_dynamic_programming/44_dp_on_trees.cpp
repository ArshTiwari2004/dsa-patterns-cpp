/*
  Pattern 44: DP on Trees
  (Post-order DP , Rerooting)

  Use it when : The best choice at a node depends on its children.
  Idea        : Each node returns a small tuple, like (take, skip), to its parent.
  Watch out   : Recomputing subtrees. Return both states in one pass.

  Practice:
    337. House Robber III (Medium)  https://leetcode.com/problems/house-robber-iii/
    968. Binary Tree Cameras (Hard)  https://leetcode.com/problems/binary-tree-cameras/
    834. Sum of Distances in Tree (Hard)  https://leetcode.com/problems/sum-of-distances-in-tree/
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

// DP on trees: every node returns a small answer (usually 2 numbers) to its parent.
// It is a postorder DFS: solve the children first, then combine at the node.

// 1) House Robber III: can't rob a node and its child together.
// return {best if we ROB this node, best if we SKIP this node}
pair<int, int> robDfs(TreeNode* root) {
    if (root == NULL) return {0, 0};
    pair<int, int> l = robDfs(root->left);
    pair<int, int> r = robDfs(root->right);
    int take = root->val + l.second + r.second;                   // rob this -> children must be skipped
    int skip = max(l.first, l.second) + max(r.first, r.second);   // skip this -> children are free to choose
    return {take, skip};
}
int rob(TreeNode* root) {
    pair<int, int> res = robDfs(root);
    return max(res.first, res.second);
}

// 2) Rerooting (Sum of Distances in Tree): the answer is needed for EVERY node as the root.
// Step 1: one DFS from node 0 gives the subtree sizes and the answer for node 0.
// Step 2: move the root from parent to child. The child's subtree (cnt[child] nodes) comes 1 closer,
//         all the other nodes (n - cnt[child]) go 1 farther.
//         ans[child] = ans[parent] - cnt[child] + (n - cnt[child])
vector<vector<int>> adj;
vector<int> cnt, ans;
int N;
void dfs1(int u, int parent) {
    cnt[u] = 1;
    for (int v : adj[u]) {
        if (v == parent) continue;
        dfs1(v, u);
        cnt[u] += cnt[v];
        ans[u] += ans[v] + cnt[v];            // every node in v's subtree is 1 edge farther from u
    }
}
void dfs2(int u, int parent) {
    for (int v : adj[u]) {
        if (v == parent) continue;
        ans[v] = ans[u] - cnt[v] + (N - cnt[v]);
        dfs2(v, u);
    }
}
vector<int> sumOfDistances(int n, vector<vector<int>>& edges) {
    N = n; adj.assign(n, {}); cnt.assign(n, 0); ans.assign(n, 0);
    for (auto& e : edges) { adj[e[0]].push_back(e[1]); adj[e[1]].push_back(e[0]); }
    dfs1(0, -1);
    dfs2(0, -1);
    return ans;
}

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(2); root->right = new TreeNode(3);
    root->left->right = new TreeNode(3); root->right->right = new TreeNode(1);
    cout << rob(root) << "\n";                            // 7
    vector<vector<int>> e = {{0, 1}, {0, 2}, {2, 3}, {2, 4}, {2, 5}};
    for (int x : sumOfDistances(6, e)) cout << x << " ";  // 8 12 6 10 10 10
    cout << "\n";
}
