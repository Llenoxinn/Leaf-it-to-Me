#include <cassert>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode *lowestCommonAncestor(TreeNode *root, TreeNode *p, TreeNode *q) {
    if (root == NULL || root == p || root == q) return root;
    TreeNode *leftRes = lowestCommonAncestor(root->left, p, q);
    TreeNode *rightRes = lowestCommonAncestor(root->right, p, q);
    if (leftRes != NULL && rightRes != NULL) return root;
    return leftRes != NULL ? leftRes : rightRes;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(3);
    TreeNode *n5 = new TreeNode(5);
    TreeNode *n1 = new TreeNode(1);
    TreeNode *n6 = new TreeNode(6);
    TreeNode *n2 = new TreeNode(2);
    TreeNode *n0 = new TreeNode(0);
    TreeNode *n8 = new TreeNode(8);
    TreeNode *n7 = new TreeNode(7);
    TreeNode *n4 = new TreeNode(4);

    root->left = n5; root->right = n1;
    n5->left = n6; n5->right = n2;
    n2->left = n7; n2->right = n4;
    n1->left = n0; n1->right = n8;

    assert(lowestCommonAncestor(root, n5, n1) == root);
    assert(lowestCommonAncestor(root, n5, n4) == n5);
    assert(lowestCommonAncestor(root, n6, n4) == n5);

    cout << "LC #236 Lowest Common Ancestor of Binary Tree: passed\n";
    destroyTree(root);
    return 0;
}
