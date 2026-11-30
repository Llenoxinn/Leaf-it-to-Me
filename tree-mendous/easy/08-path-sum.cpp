#include <cassert>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

bool hasPathSum(TreeNode *root, int targetSum) {
    if (root == NULL) return false;
    if (root->left == NULL && root->right == NULL) {
        return root->val == targetSum;
    }
    int rem = targetSum - root->val;
    return hasPathSum(root->left, rem) || hasPathSum(root->right, rem);
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(5);
    root->left = new TreeNode(4);
    root->right = new TreeNode(8);
    root->left->left = new TreeNode(11);
    root->left->left->left = new TreeNode(7);
    root->left->left->right = new TreeNode(2);
    root->right->left = new TreeNode(13);
    root->right->right = new TreeNode(4);
    root->right->right->right = new TreeNode(1);

    assert(hasPathSum(root, 22));
    assert(!hasPathSum(root, 5)); // 5 is not a leaf!
    assert(!hasPathSum(NULL, 0));

    // Pitfall test: 1 -> left(2), targetSum = 1 must be false
    TreeNode *trap = new TreeNode(1);
    trap->left = new TreeNode(2);
    assert(!hasPathSum(trap, 1));

    cout << "LC #112 Path Sum: passed\n";
    destroyTree(root);
    destroyTree(trap);
    return 0;
}
