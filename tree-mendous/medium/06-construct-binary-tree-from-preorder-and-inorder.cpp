#include <cassert>
#include <iostream>
#include <unordered_map>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode *buildHelper(vector<int> &preorder, int &preIdx,
                      int inL, int inR, unordered_map<int, int> &inPos) {
    if (inL > inR) return NULL;
    int rootVal = preorder[preIdx++];
    TreeNode *root = new TreeNode(rootVal);
    int mid = inPos[rootVal];
    root->left = buildHelper(preorder, preIdx, inL, mid - 1, inPos);
    root->right = buildHelper(preorder, preIdx, mid + 1, inR, inPos);
    return root;
}

TreeNode *buildTree(vector<int> &preorder, vector<int> &inorder) {
    unordered_map<int, int> inPos;
    for (int i = 0; i < (int)inorder.size(); i++) inPos[inorder[i]] = i;
    int preIdx = 0;
    return buildHelper(preorder, preIdx, 0, (int)inorder.size() - 1, inPos);
}

void postOrder(TreeNode *r, vector<int> &out) {
    if (r == NULL) return;
    postOrder(r->left, out);
    postOrder(r->right, out);
    out.push_back(r->val);
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    vector<int> pre = {3, 9, 20, 15, 7};
    vector<int> in = {9, 3, 15, 20, 7};
    TreeNode *root = buildTree(pre, in);

    vector<int> post;
    postOrder(root, post);
    vector<int> expectedPost = {9, 15, 7, 20, 3};
    assert(post == expectedPost);

    cout << "LC #105 Construct Binary Tree from Preorder & Inorder: passed\n";
    destroyTree(root);
    return 0;
}
