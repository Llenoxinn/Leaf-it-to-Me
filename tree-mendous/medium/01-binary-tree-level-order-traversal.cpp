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

vector<vector<int>> levelOrder(TreeNode *root) {
    vector<vector<int>> levels;
    if (root == NULL) return levels;

    queue<TreeNode*> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = (int)q.size();
        vector<int> layer;
        for (int i = 0; i < levelSize; i++) {
            TreeNode *curr = q.front();
            q.pop();
            layer.push_back(curr->val);
            if (curr->left != NULL) q.push(curr->left);
            if (curr->right != NULL) q.push(curr->right);
        }
        levels.push_back(layer);
    }
    return levels;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);

    vector<vector<int>> res = levelOrder(root);
    vector<vector<int>> expected = {{3}, {9, 20}, {15, 7}};
    assert(res == expected);
    assert(levelOrder(NULL).empty());

    cout << "LC #102 Binary Tree Level Order Traversal: passed\n";
    destroyTree(root);
    return 0;
}
