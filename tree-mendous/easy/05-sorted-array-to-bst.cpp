#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

TreeNode *buildBST(vector<int> &nums, int lo, int hi) {
    if (lo > hi) return NULL;
    int mid = lo + (hi - lo) / 2;
    TreeNode *root = new TreeNode(nums[mid]);
    root->left = buildBST(nums, lo, mid - 1);
    root->right = buildBST(nums, mid + 1, hi);
    return root;
}

TreeNode *sortedArrayToBST(vector<int> &nums) {
    return buildBST(nums, 0, (int)nums.size() - 1);
}

int checkBalanced(TreeNode *n) {
    if (n == NULL) return 0;
    int lh = checkBalanced(n->left);
    int rh = checkBalanced(n->right);
    if (lh == -1 || rh == -1 || abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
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
    vector<int> nums = {-10, -3, 0, 5, 9};
    TreeNode *root = sortedArrayToBST(nums);

    assert(checkBalanced(root) != -1);
    vector<int> in;
    inOrder(root, in);
    assert(in == nums);

    cout << "LC #108 Sorted Array to BST: root=" << root->val << " (passed)\n";
    destroyTree(root);
    return 0;
}
