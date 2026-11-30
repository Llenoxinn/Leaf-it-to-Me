#include <cassert>
#include <climits>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

bool validateRange(TreeNode *n, long long lo, long long hi) {
    if (n == NULL) return true;
    if (n->val <= lo || n->val >= hi) return false;
    return validateRange(n->left, lo, n->val) &&
           validateRange(n->right, n->val, hi);
}

bool isValidBST(TreeNode *root) {
    return validateRange(root, LLONG_MIN, LLONG_MAX);
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *valid = new TreeNode(5);
    valid->left = new TreeNode(1);
    valid->right = new TreeNode(7);
    valid->right->left = new TreeNode(6);
    valid->right->right = new TreeNode(8);
    assert(isValidBST(valid));

    // Classic trap: 4 is in right subtree of 5
    TreeNode *trap = new TreeNode(5);
    trap->left = new TreeNode(1);
    trap->right = new TreeNode(6);
    trap->right->left = new TreeNode(4);
    trap->right->right = new TreeNode(7);
    assert(!isValidBST(trap));

    // Edge case: single INT_MIN / INT_MAX node
    TreeNode *edge = new TreeNode(INT_MAX);
    assert(isValidBST(edge));

    cout << "LC #98 Validate Binary Search Tree: passed\n";
    destroyTree(valid);
    destroyTree(trap);
    destroyTree(edge);
    return 0;
}
