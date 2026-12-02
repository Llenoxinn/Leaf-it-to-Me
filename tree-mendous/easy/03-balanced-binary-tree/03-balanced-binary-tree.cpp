#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

struct TreeArena {
    vector<int> val;
    vector<int> left;
    vector<int> right;

    int newNode(int v) {
        int idx = (int)val.size();
        val.push_back(v);
        left.push_back(-1);
        right.push_back(-1);
        return idx;
    }
};

int treeHeight(TreeArena &t, int u) {
    if (u == -1) return 0;
    int lh = treeHeight(t, t.left[u]);
    int rh = treeHeight(t, t.right[u]);
    return 1 + (lh > rh ? lh : rh);
}

// Approach 1: Top-Down Height Recomputation — O(n^2) worst case
bool isBalancedTopDown(TreeArena &t, int u) {
    if (u == -1) return true;
    int lh = treeHeight(t, t.left[u]);
    int rh = treeHeight(t, t.right[u]);
    if (abs(lh - rh) > 1) return false;
    return isBalancedTopDown(t, t.left[u]) && isBalancedTopDown(t, t.right[u]);
}

// Returns height (>= 0) if balanced, or -1 immediately on any violation
int checkHeight(TreeArena &t, int u) {
    if (u == -1) return 0;
    int lh = checkHeight(t, t.left[u]);
    if (lh == -1) return -1;
    int rh = checkHeight(t, t.right[u]);
    if (rh == -1) return -1;
    if (abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
}

// Approach 2 (Fastest Optimal): Bottom-Up Sentinel DFS — O(n) time, O(h) space
bool isBalancedBottomUp(TreeArena &t, int root) {
    return checkHeight(t, root) != -1;
}

int main() {
    TreeArena emptyTree;
    assert(isBalancedTopDown(emptyTree, -1));
    assert(isBalancedBottomUp(emptyTree, -1));

    TreeArena bal;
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

    TreeArena unbal;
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

    // Trap: root has balanced subtree heights (2 vs 2) if only checked globally,
    // wait: left subtree is skewed (height 2) vs right skewed (height 2) internally balanced
    // Case where root |lh - rh| <= 1 but child violates:
    TreeArena deepTrap;
    int r = deepTrap.newNode(1);
    int l1 = deepTrap.newNode(2);
    int r1 = deepTrap.newNode(2);
    int l2 = deepTrap.newNode(3);
    int r2 = deepTrap.newNode(3);
    int l3 = deepTrap.newNode(4);
    int r3 = deepTrap.newNode(4);
    deepTrap.left[r] = l1;
    deepTrap.right[r] = r1;
    deepTrap.left[l1] = l2;
    deepTrap.left[l2] = l3;
    deepTrap.right[r1] = r2;
    deepTrap.right[r2] = r3;
    assert(!isBalancedTopDown(deepTrap, r));
    assert(!isBalancedBottomUp(deepTrap, r));

    cout << "LC #110 Balanced Binary Tree: TopDown & BottomUp passed\n";
    return 0;
}
