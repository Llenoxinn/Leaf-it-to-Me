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

struct SubtreeInfo {
    bool isBST;
    int minVal;
    int maxVal;
    int sum;
};

SubtreeInfo dfsBST(TreeNode *n, int &bestSum) {
    if (n == NULL) return {true, INT_MAX, INT_MIN, 0};

    SubtreeInfo L = dfsBST(n->left, bestSum);
    SubtreeInfo R = dfsBST(n->right, bestSum);

    if (L.isBST && R.isBST && L.maxVal < n->val && n->val < R.minVal) {
        int total = n->val + L.sum + R.sum;
        if (total > bestSum) bestSum = total;
        int mn = n->val < L.minVal ? n->val : L.minVal;
        int mx = n->val > R.maxVal ? n->val : R.maxVal;
        return {true, mn, mx, total};
    }
    return {false, 0, 0, 0};
}

int maxSumBST(TreeNode *root) {
    int bestSum = 0;
    dfsBST(root, bestSum);
    return bestSum;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(4);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    root->right = new TreeNode(3);
    root->right->left = new TreeNode(2);
    root->right->right = new TreeNode(5);
    root->right->right->left = new TreeNode(4);
    root->right->right->right = new TreeNode(6);

    assert(maxSumBST(root) == 20);

    // All-negative tree -> empty BST sum is 0
    TreeNode *neg = new TreeNode(-4);
    neg->left = new TreeNode(-2);
    neg->right = new TreeNode(-5);
    assert(maxSumBST(neg) == 0);

    cout << "LC #1373 Maximum Sum BST in Binary Tree: passed\n";
    destroyTree(root);
    destroyTree(neg);
    return 0;
}
