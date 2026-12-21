/*
  Pattern 24: Tree BFS
  (Level-order traversal)

  Use it when : Level by level: views, zigzag, minimum depth.
  Idea        : Use a queue. Freeze its size at the start of each level.
  Watch out   : Mixing nodes of two levels in one loop.

  Practice:
    102. Binary Tree Level Order Traversal (Medium)  https://leetcode.com/problems/binary-tree-level-order-traversal/
    199. Binary Tree Right Side View (Medium)  https://leetcode.com/problems/binary-tree-right-side-view/
    103. Binary Tree Zigzag Level Order Traversal (Medium)  https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

// Level order = BFS with a queue.
// The trick: take the queue size at the START of the level.
// That many nodes belong to this level, whatever we push now belongs to the next level.
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> res;
    if (root == NULL) return res;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int size = q.size();                  // number of nodes in this level
        vector<int> level;
        for (int i = 0; i < size; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);
            if (node->left) q.push(node->left);
            if (node->right) q.push(node->right);
        }
        res.push_back(level);
    }
    return res;
}
// With this one template:
//   right side view   -> last element of every level
//   zigzag            -> reverse every second level
//   level average     -> sum of the level / size
//   minimum depth     -> first level that has a leaf

vector<int> rightSideView(TreeNode* root) {
    vector<int> res;
    for (auto& level : levelOrder(root)) res.push_back(level.back());
    return res;
}

vector<vector<int>> zigzag(TreeNode* root) {
    vector<vector<int>> res = levelOrder(root);
    for (int i = 1; i < (int)res.size(); i += 2) reverse(res[i].begin(), res[i].end());
    return res;
}

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9); root->right = new TreeNode(20);
    root->right->left = new TreeNode(15); root->right->right = new TreeNode(7);
    cout << levelOrder(root).size() << "\n";              // 3 levels
    for (int x : rightSideView(root)) cout << x << " ";   // 3 20 7
    cout << "\n" << zigzag(root)[1][0] << "\n";           // 20
}
