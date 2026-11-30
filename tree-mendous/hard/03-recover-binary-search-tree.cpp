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

void findSwapped(TreeNode *curr, TreeNode *&prev, TreeNode *&first, TreeNode *&second) {
    if (curr == NULL) return;
    findSwapped(curr->left, prev, first, second);
    if (prev != NULL && prev->val > curr->val) {
        if (first == NULL) first = prev;
        second = curr;
    }
    prev = curr;
    findSwapped(curr->right, prev, first, second);
}

void recoverTree(TreeNode *root) {
    TreeNode *prev = NULL, *first = NULL, *second = NULL;
    findSwapped(root, prev, first, second);
    if (first != NULL && second != NULL) {
        int tmp = first->val;
        first->val = second->val;
        second->val = tmp;
    }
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
    // Case 1: Adjacent swap (1 and 3 swapped in 1 <- 3 -> 2? Wait: [3, 1, null, null, 2] -> inorder 1,2,3)
    TreeNode *t1 = new TreeNode(1);
    t1->left = new TreeNode(3);
    t1->left->right = new TreeNode(2);
    recoverTree(t1);
    vector<int> out1;
    inOrder(t1, out1);
    vector<int> exp1 = {1, 2, 3};
    assert(out1 == exp1);

    // Case 2: Non-adjacent swap (2 and 3 swapped in 3(1, 4(2, _)))
    TreeNode *t2 = new TreeNode(3);
    t2->left = new TreeNode(1);
    t2->right = new TreeNode(4);
    t2->right->left = new TreeNode(2);
    recoverTree(t2);
    vector<int> out2;
    inOrder(t2, out2);
    vector<int> exp2 = {1, 2, 3, 4};
    assert(out2 == exp2);

    cout << "LC #99 Recover Binary Search Tree: passed\n";
    destroyTree(t1);
    destroyTree(t2);
    return 0;
}
