#include <cassert>
#include <iostream>
#include <queue>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

int maxDepthDFS(TreeNode *root) {
    if (root == NULL) return 0;
    int lh = maxDepthDFS(root->left);
    int rh = maxDepthDFS(root->right);
    return 1 + (lh > rh ? lh : rh);
}

int maxDepthBFS(TreeNode *root) {
    if (root == NULL) return 0;
    queue<TreeNode*> q;
    q.push(root);
    int levels = 0;
    while (!q.empty()) {
        int levelSize = (int)q.size();
        for (int i = 0; i < levelSize; i++) {
            TreeNode *curr = q.front();
            q.pop();
            if (curr->left != NULL) q.push(curr->left);
            if (curr->right != NULL) q.push(curr->right);
        }
        levels++;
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
    assert(maxDepthDFS(NULL) == 0);
    assert(maxDepthBFS(NULL) == 0);

    TreeNode *root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);

    assert(maxDepthDFS(root) == 3);
    assert(maxDepthBFS(root) == 3);

    cout << "LC #104 Maximum Depth: DFS=" << maxDepthDFS(root)
         << ", BFS=" << maxDepthBFS(root) << " (passed)\n";
    destroyTree(root);
    return 0;
}
