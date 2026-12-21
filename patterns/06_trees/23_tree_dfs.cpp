/*
  Pattern 23: Tree DFS
  (Preorder , Inorder , Postorder)

  Use it when : Height, diameter, path sums: anything a subtree can report upward.
  Idea        : Decide what each call returns to its parent, and what it updates globally.
  Watch out   : The value you return is often not the answer you track.

  Practice:
    104. Maximum Depth of Binary Tree (Easy)  https://leetcode.com/problems/maximum-depth-of-binary-tree/
    543. Diameter of Binary Tree (Easy)  https://leetcode.com/problems/diameter-of-binary-tree/
    124. Binary Tree Maximum Path Sum (Hard)  https://leetcode.com/problems/binary-tree-maximum-path-sum/
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

// 1) the three traversals (only the position of the "visit" line changes)
void inorder(TreeNode* root, vector<int>& res) {
    if (root == NULL) return;
    inorder(root->left, res);
    res.push_back(root->val);                 // preorder: put this line first, postorder: put it last
    inorder(root->right, res);
}

// inorder without recursion, using a stack (asked sometimes)
vector<int> inorderIterative(TreeNode* root) {
    vector<int> res;
    stack<TreeNode*> st;
    TreeNode* cur = root;
    while (cur != NULL || !st.empty()) {
        while (cur != NULL) { st.push(cur); cur = cur->left; }   // go left as far as possible
        cur = st.top(); st.pop();
        res.push_back(cur->val);
        cur = cur->right;
    }
    return res;
}

// 2) height: ask left, ask right, add 1
int height(TreeNode* root) {
    if (root == NULL) return 0;
    return 1 + max(height(root->left), height(root->right));
}

// 3) Diameter: IMPORTANT idea for many tree questions.
// what we RETURN to the parent (height) is different from the ANSWER we update (left + right)
int diameterAns = 0;
int diameterDfs(TreeNode* root) {
    if (root == NULL) return 0;
    int l = diameterDfs(root->left);
    int r = diameterDfs(root->right);
    diameterAns = max(diameterAns, l + r);    // path passing through this node
    return 1 + max(l, r);                     // parent can use only one side
}

// 4) Max Path Sum: same idea, just ignore a side if it is negative
int pathAns = INT_MIN;
int pathDfs(TreeNode* root) {
    if (root == NULL) return 0;
    int l = max(0, pathDfs(root->left));
    int r = max(0, pathDfs(root->right));
    pathAns = max(pathAns, root->val + l + r);
    return root->val + max(l, r);
}

int main() {
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2); root->right = new TreeNode(3);
    root->left->left = new TreeNode(4); root->left->right = new TreeNode(5);
    for (int x : inorderIterative(root)) cout << x << " ";   // 4 2 5 1 3
    cout << "\n" << height(root) << "\n";                    // 3
    diameterDfs(root); cout << diameterAns << "\n";          // 3
    pathDfs(root); cout << pathAns << "\n";                  // 11
}
