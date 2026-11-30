#include <cassert>
#include <iostream>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

// States: 0 = NEEDS_COVER, 1 = HAS_CAMERA, 2 = COVERED
int cameraDFS(TreeNode *n, int &cameras) {
    if (n == NULL) return 2;
    int L = cameraDFS(n->left, cameras);
    int R = cameraDFS(n->right, cameras);
    if (L == 0 || R == 0) {
        cameras++;
        return 1;
    }
    if (L == 1 || R == 1) return 2;
    return 0;
}

int minCameraCover(TreeNode *root) {
    int cameras = 0;
    if (cameraDFS(root, cameras) == 0) cameras++;
    return cameras;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *t1 = new TreeNode(0);
    t1->left = new TreeNode(0);
    t1->left->left = new TreeNode(0);
    t1->left->right = new TreeNode(0);
    assert(minCameraCover(t1) == 1);

    // Chain of 5 nodes: 0 -> 0 -> 0 -> 0 -> 0 needs 2 cameras
    TreeNode *t2 = new TreeNode(0);
    t2->left = new TreeNode(0);
    t2->left->left = new TreeNode(0);
    t2->left->left->left = new TreeNode(0);
    t2->left->left->left->right = new TreeNode(0);
    assert(minCameraCover(t2) == 2);

    // Single node needs 1 camera
    TreeNode *single = new TreeNode(0);
    assert(minCameraCover(single) == 1);

    cout << "LC #968 Binary Tree Cameras: passed\n";
    destroyTree(t1);
    destroyTree(t2);
    destroyTree(single);
    return 0;
}
