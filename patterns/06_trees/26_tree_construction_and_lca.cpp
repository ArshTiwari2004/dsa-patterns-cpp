/*
  Pattern 26: Tree Construction & LCA
  (Lowest Common Ancestor , Serialization)

  Use it when : Build a tree from traversals, or find where two nodes meet.
  Idea        : Preorder gives the root, inorder splits left and right. LCA is where the targets separate.
  Watch out   : Linear index search inside the recursion. Use a hash map.

  Practice:
    105. Construct Binary Tree from Preorder and Inorder Traversal (Medium)  https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/
    236. Lowest Common Ancestor of a Binary Tree (Medium)  https://leetcode.com/problems/lowest-common-ancestor-of-a-binary-tree/
    297. Serialize and Deserialize Binary Tree (Hard)  https://leetcode.com/problems/serialize-and-deserialize-binary-tree/
*/

#include <bits/stdc++.h>
using namespace std;

struct TreeNode {
    int val;
    TreeNode *left, *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

// 1) Build tree from preorder + inorder
// preorder's first element is the root. Find it in inorder:
// everything on its left is the left subtree, everything on its right is the right subtree.
unordered_map<int, int> pos;                  // value -> index in inorder (so we don't search every time)
int preIdx;
TreeNode* build(vector<int>& preorder, int inL, int inR) {
    if (inL > inR) return NULL;
    TreeNode* root = new TreeNode(preorder[preIdx++]);
    int mid = pos[root->val];
    root->left = build(preorder, inL, mid - 1);       // left first, because preorder is root-left-right
    root->right = build(preorder, mid + 1, inR);
    return root;
}
TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
    pos.clear(); preIdx = 0;
    for (int i = 0; i < (int)inorder.size(); i++) pos[inorder[i]] = i;
    return build(preorder, 0, inorder.size() - 1);
}

// 2) Lowest Common Ancestor in a normal binary tree
// if p is found on one side and q on the other, this node is the LCA
TreeNode* lca(TreeNode* root, TreeNode* p, TreeNode* q) {
    if (root == NULL || root == p || root == q) return root;
    TreeNode* left = lca(root->left, p, q);
    TreeNode* right = lca(root->right, p, q);
    if (left != NULL && right != NULL) return root;
    return left != NULL ? left : right;
}

// 3) Serialize / deserialize: preorder with "#" for NULL
void serialize(TreeNode* root, string& out) {
    if (root == NULL) { out += "# "; return; }
    out += to_string(root->val) + " ";
    serialize(root->left, out);
    serialize(root->right, out);
}
TreeNode* deserialize(stringstream& in) {
    string token;
    in >> token;
    if (token == "#") return NULL;
    TreeNode* root = new TreeNode(stoi(token));
    root->left = deserialize(in);
    root->right = deserialize(in);
    return root;
}

int main() {
    vector<int> pre = {3, 9, 20, 15, 7}, in = {9, 3, 15, 20, 7};
    TreeNode* root = buildTree(pre, in);
    cout << root->val << " " << root->right->left->val << "\n";              // 3 15
    cout << lca(root, root->right->left, root->right->right)->val << "\n";   // 20
    string s; serialize(root, s);
    cout << s << "\n";                                                       // 3 9 # # 20 15 # # 7 # #
    stringstream ss(s);
    cout << deserialize(ss)->right->val << "\n";                             // 20
}
