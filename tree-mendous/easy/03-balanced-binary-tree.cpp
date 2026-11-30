#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

// Returns height (>=0) if balanced, or -1 if unbalanced
int checkHeight(TreeNode *n) {
    if (n == NULL) return 0;
    int lh = checkHeight(n->left);
    if (lh == -1) return -1;
    int rh = checkHeight(n->right);
    if (rh == -1) return -1;
    if (abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
}

bool isBalanced(TreeNode *root) {
    return checkHeight(root) != -1;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *bal = new TreeNode(3);
    bal->left = new TreeNode(9);
    bal->right = new TreeNode(20);
    bal->right->left = new TreeNode(15);
    bal->right->right = new TreeNode(7);
    assert(isBalanced(bal));

    TreeNode *unbal = new TreeNode(1);
    unbal->left = new TreeNode(2);
    unbal->right = new TreeNode(2);
    unbal->left->left = new TreeNode(3);
    unbal->left->right = new TreeNode(3);
    unbal->left->left->left = new TreeNode(4);
    unbal->left->left->right = new TreeNode(4);
    assert(!isBalanced(unbal));

    cout << "LC #110 Balanced Binary Tree: passed\n";
    destroyTree(bal);
    destroyTree(unbal);
    return 0;
}
