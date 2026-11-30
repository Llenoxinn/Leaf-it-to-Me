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

int maxGain(TreeNode *n, int &best) {
    if (n == NULL) return 0;
    int lg = maxGain(n->left, best);
    if (lg < 0) lg = 0;
    int rg = maxGain(n->right, best);
    if (rg < 0) rg = 0;

    int through = n->val + lg + rg;
    if (through > best) best = through;

    return n->val + (lg > rg ? lg : rg);
}

int maxPathSum(TreeNode *root) {
    int best = INT_MIN;
    maxGain(root, best);
    return best;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(-10);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);
    assert(maxPathSum(root) == 42);

    // Edge case: all negative nodes
    TreeNode *neg = new TreeNode(-3);
    assert(maxPathSum(neg) == -3);

    cout << "LC #124 Binary Tree Maximum Path Sum: passed\n";
    destroyTree(root);
    destroyTree(neg);
    return 0;
}
