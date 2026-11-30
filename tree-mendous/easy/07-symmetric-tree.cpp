#include <cassert>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

bool isMirror(TreeNode *a, TreeNode *b) {
    if (a == NULL && b == NULL) return true;
    if (a == NULL || b == NULL) return false;
    if (a->val != b->val) return false;
    return isMirror(a->left, b->right) && isMirror(a->right, b->left);
}

bool isSymmetric(TreeNode *root) {
    if (root == NULL) return true;
    return isMirror(root->left, root->right);
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *sym = new TreeNode(1);
    sym->left = new TreeNode(2);
    sym->right = new TreeNode(2);
    sym->left->left = new TreeNode(3);
    sym->left->right = new TreeNode(4);
    sym->right->left = new TreeNode(4);
    sym->right->right = new TreeNode(3);
    assert(isSymmetric(sym));

    TreeNode *asym = new TreeNode(1);
    asym->left = new TreeNode(2);
    asym->right = new TreeNode(2);
    asym->left->right = new TreeNode(3);
    asym->right->right = new TreeNode(3);
    assert(!isSymmetric(asym));

    cout << "LC #101 Symmetric Tree: passed\n";
    destroyTree(sym);
    destroyTree(asym);
    return 0;
}
