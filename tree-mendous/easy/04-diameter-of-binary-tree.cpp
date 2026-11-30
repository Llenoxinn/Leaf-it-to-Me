#include <cassert>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

int dfsHeight(TreeNode *n, int &bestDiameter) {
    if (n == NULL) return 0;
    int lh = dfsHeight(n->left, bestDiameter);
    int rh = dfsHeight(n->right, bestDiameter);
    if (lh + rh > bestDiameter) bestDiameter = lh + rh;
    return 1 + (lh > rh ? lh : rh);
}

int diameterOfBinaryTree(TreeNode *root) {
    int best = 0;
    dfsHeight(root, best);
    return best;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    assert(diameterOfBinaryTree(root) == 3);

    TreeNode *single = new TreeNode(42);
    assert(diameterOfBinaryTree(single) == 0);

    cout << "LC #543 Diameter of Binary Tree: passed\n";
    destroyTree(root);
    destroyTree(single);
    return 0;
}
