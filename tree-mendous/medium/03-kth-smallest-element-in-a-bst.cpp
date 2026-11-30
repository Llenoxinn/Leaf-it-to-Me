#include <cassert>
#include <iostream>
#include <stack>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

int kthSmallest(TreeNode *root, int k) {
    stack<TreeNode*> st;
    TreeNode *curr = root;
    while (curr != NULL || !st.empty()) {
        while (curr != NULL) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        st.pop();
        k--;
        if (k == 0) return curr->val;
        curr = curr->right;
    }
    return -1;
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
    root->left->left->left = new TreeNode(1);

    assert(kthSmallest(root, 1) == 1);
    assert(kthSmallest(root, 3) == 3);
    assert(kthSmallest(root, 6) == 6);

    cout << "LC #230 Kth Smallest in a BST: passed\n";
    destroyTree(root);
    return 0;
}
