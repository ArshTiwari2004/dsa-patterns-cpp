/*
  Pattern 25: Binary Search Tree
  (Inorder = sorted)

  Use it when : An ordered tree: validate, k-th smallest, successor, LCA.
  Idea        : Inorder gives sorted order. Pass (low, high) bounds down the tree.
  Watch out   : Checking only a node's direct children.

  Practice:
    98. Validate Binary Search Tree (Medium)  https://leetcode.com/problems/validate-binary-search-tree/
    230. Kth Smallest Element in a BST (Medium)  https://leetcode.com/problems/kth-smallest-element-in-a-bst/
    235. Lowest Common Ancestor of a Binary Search Tree (Medium)  https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-search-tree/
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

// BST rule: everything in the left subtree is smaller, everything in the right is bigger.
// Most important fact: INORDER of a BST is SORTED.

// 1) search / insert: go left or right like binary search, O(height)
TreeNode* insertBST(TreeNode* root, int val) {
    if (root == NULL) return new TreeNode(val);
    if (val < root->val) root->left = insertBST(root->left, val);
    else root->right = insertBST(root->right, val);
    return root;
}

// 2) validate: every node must be inside a (low, high) range that comes from its ancestors.
// checking only with the direct children is WRONG.
bool isValid(TreeNode* root, long long low, long long high) {
    if (root == NULL) return true;
    if (root->val <= low || root->val >= high) return false;
    return isValid(root->left, low, root->val) && isValid(root->right, root->val, high);
}
bool isValidBST(TreeNode* root) { return isValid(root, LLONG_MIN, LLONG_MAX); }

// 3) kth smallest: do inorder and stop at the kth node
void kthHelper(TreeNode* root, int& k, int& ans) {
    if (root == NULL || k == 0) return;
    kthHelper(root->left, k, ans);
    if (k > 0 && --k == 0) { ans = root->val; return; }
    kthHelper(root->right, k, ans);
}
int kthSmallest(TreeNode* root, int k) {
    int ans = -1;
    kthHelper(root, k, ans);
    return ans;
}

// 4) LCA in a BST: the first node where p and q go to different sides
TreeNode* lcaBST(TreeNode* root, int p, int q) {
    while (root != NULL) {
        if (p < root->val && q < root->val) root = root->left;
        else if (p > root->val && q > root->val) root = root->right;
        else return root;
    }
    return NULL;
}

int main() {
    TreeNode* root = NULL;
    for (int x : {6, 2, 8, 0, 4, 7, 9}) root = insertBST(root, x);
    cout << isValidBST(root) << "\n";             // 1
    cout << kthSmallest(root, 3) << "\n";         // 4
    cout << lcaBST(root, 0, 4)->val << "\n";      // 2
}
