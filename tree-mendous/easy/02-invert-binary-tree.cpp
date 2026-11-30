#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode *invertTree(TreeNode *root) {
    if (root == NULL) return NULL;
    TreeNode *tmp = root->left;
    root->left = root->right;
    root->right = tmp;
    invertTree(root->left);
    invertTree(root->right);
    return root;
}

void inOrder(TreeNode *r, vector<int> &out) {
    if (r == NULL) return;
    inOrder(r->left, out);
    out.push_back(r->val);
    inOrder(r->right, out);
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(4);
    root->left = new TreeNode(2);
    root->right = new TreeNode(7);
    root->left->left = new TreeNode(1);
    root->left->right = new TreeNode(3);
    root->right->left = new TreeNode(6);
    root->right->right = new TreeNode(9);

    root = invertTree(root);
    vector<int> in;
    inOrder(root, in);
    vector<int> expected = {9, 7, 6, 4, 3, 2, 1};
    assert(in == expected);

    cout << "LC #226 Invert Binary Tree: passed\n";
    destroyTree(root);
    return 0;
}
