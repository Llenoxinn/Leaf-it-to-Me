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

TreeNode *deleteNode(TreeNode *root, int key) {
    if (root == NULL) return NULL;
    if (key < root->val) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->val) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == NULL) {
            TreeNode *r = root->right;
            delete root;
            return r;
        }
        if (root->right == NULL) {
            TreeNode *l = root->left;
            delete root;
            return l;
        }
        TreeNode *succ = root->right;
        while (succ->left != NULL) succ = succ->left;
        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
    }
    return root;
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
    TreeNode *root = new TreeNode(5);
    root->left = new TreeNode(3);
    root->right = new TreeNode(6);
    root->left->left = new TreeNode(2);
    root->left->right = new TreeNode(4);
    root->right->right = new TreeNode(7);

    root = deleteNode(root, 3);
    vector<int> in;
    inOrder(root, in);
    vector<int> expected1 = {2, 4, 5, 6, 7};
    assert(in == expected1);

    root = deleteNode(root, 5); // delete root with 2 children
    in.clear();
    inOrder(root, in);
    vector<int> expected2 = {2, 4, 6, 7};
    assert(in == expected2);

    cout << "LC #450 Delete Node in a BST: passed\n";
    destroyTree(root);
    return 0;
}
