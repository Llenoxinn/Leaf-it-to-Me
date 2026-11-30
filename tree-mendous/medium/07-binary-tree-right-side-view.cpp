#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

vector<int> rightSideViewBFS(TreeNode *root) {
    vector<int> view;
    if (root == NULL) return view;
    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = (int)q.size();
        for (int i = 0; i < levelSize; i++) {
            TreeNode *curr = q.front();
            q.pop();
            if (i == levelSize - 1) view.push_back(curr->val);
            if (curr->left != NULL) q.push(curr->left);
            if (curr->right != NULL) q.push(curr->right);
        }
    }
    return view;
}

void dfsRightFirst(TreeNode *n, int depth, vector<int> &view) {
    if (n == NULL) return;
    if (depth == (int)view.size()) view.push_back(n->val);
    dfsRightFirst(n->right, depth + 1, view);
    dfsRightFirst(n->left, depth + 1, view);
}

vector<int> rightSideViewDFS(TreeNode *root) {
    vector<int> view;
    dfsRightFirst(root, 0, view);
    return view;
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
    root->left->right = new TreeNode(5);
    root->right->right = new TreeNode(4);
    root->left->right->left = new TreeNode(7); // deeper left subtree!

    vector<int> expected = {1, 3, 4, 7};
    assert(rightSideViewBFS(root) == expected);
    assert(rightSideViewDFS(root) == expected);

    cout << "LC #199 Binary Tree Right Side View: passed\n";
    destroyTree(root);
    return 0;
}
