#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

#define MAX_NODES 1024

struct RawTree {
    int val[MAX_NODES];
    int left[MAX_NODES];
    int right[MAX_NODES];
    int count;

    void init() { count = 0; }

    int newNode(int v) {
        int idx = count++;
        val[idx] = v;
        left[idx] = -1;
        right[idx] = -1;
        return idx;
    }
};

int treeHeight(RawTree &t, int u) {
    if (u == -1) return 0;
    int lh = treeHeight(t, t.left[u]);
    int rh = treeHeight(t, t.right[u]);
    return 1 + (lh > rh ? lh : rh);
}

bool isBalancedTopDown(RawTree &t, int u) {
    if (u == -1) return true;
    int lh = treeHeight(t, t.left[u]);
    int rh = treeHeight(t, t.right[u]);
    if (abs(lh - rh) > 1) return false;
    return isBalancedTopDown(t, t.left[u]) && isBalancedTopDown(t, t.right[u]);
}

int checkHeight(RawTree &t, int u) {
    if (u == -1) return 0;
    int lh = checkHeight(t, t.left[u]);
    if (lh == -1) return -1;
    int rh = checkHeight(t, t.right[u]);
    if (rh == -1) return -1;
    if (abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
}

bool isBalancedBottomUp(RawTree &t, int root) {
    return checkHeight(t, root) != -1;
}

int main() {
    RawTree emptyTree;
    emptyTree.init();
    assert(isBalancedTopDown(emptyTree, -1));
    assert(isBalancedBottomUp(emptyTree, -1));

    RawTree bal;
    bal.init();
    int b3 = bal.newNode(3);
    int b9 = bal.newNode(9);
    int b20 = bal.newNode(20);
    int b15 = bal.newNode(15);
    int b7 = bal.newNode(7);
    bal.left[b3] = b9;
    bal.right[b3] = b20;
    bal.left[b20] = b15;
    bal.right[b20] = b7;
    assert(isBalancedTopDown(bal, b3));
    assert(isBalancedBottomUp(bal, b3));

    RawTree unbal;
    unbal.init();
    int u1 = unbal.newNode(1);
    int u2l = unbal.newNode(2);
    int u2r = unbal.newNode(2);
    int u3l = unbal.newNode(3);
    int u3r = unbal.newNode(3);
    int u4l = unbal.newNode(4);
    int u4r = unbal.newNode(4);
    unbal.left[u1] = u2l;
    unbal.right[u1] = u2r;
    unbal.left[u2l] = u3l;
    unbal.right[u2l] = u3r;
    unbal.left[u3l] = u4l;
    unbal.right[u3l] = u4r;
    assert(!isBalancedTopDown(unbal, u1));
    assert(!isBalancedBottomUp(unbal, u1));

    cout << "LC #110 Balanced Binary Tree (raw array): passed\n";
    return 0;
}
