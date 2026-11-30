#include <cassert>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

bool isSameTree(TreeNode *p, TreeNode *q) {
    if (p == NULL && q == NULL) return true;
    if (p == NULL || q == NULL) return false;
    if (p->val != q->val) return false;
    return isSameTree(p->left, q->left) && isSameTree(p->right, q->right);
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *a = new TreeNode(1);
    a->left = new TreeNode(2);
    a->right = new TreeNode(3);

    TreeNode *b = new TreeNode(1);
    b->left = new TreeNode(2);
    b->right = new TreeNode(3);

    TreeNode *c = new TreeNode(1);
    c->right = new TreeNode(2);

    assert(isSameTree(a, b));
    assert(!isSameTree(a, c));
    assert(isSameTree(NULL, NULL));

    cout << "LC #100 Same Tree: passed\n";
    destroyTree(a);
    destroyTree(b);
    destroyTree(c);
    return 0;
}
