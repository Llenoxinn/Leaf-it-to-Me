#include <cassert>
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

int nodeHeight(TreeArena &t, int u) {
    if (u == -1) return 0;
    int lh = nodeHeight(t, t.left[u]);
    int rh = nodeHeight(t, t.right[u]);
    return 1 + (lh > rh ? lh : rh);
}

// Approach 1: Top-Down Height Recomputation — O(n^2) worst case
int diameterTopDown(TreeArena &t, int u) {
    if (u == -1) return 0;
    int throughU = nodeHeight(t, t.left[u]) + nodeHeight(t, t.right[u]);
    int leftBest = diameterTopDown(t, t.left[u]);
    int rightBest = diameterTopDown(t, t.right[u]);
    int childBest = leftBest > rightBest ? leftBest : rightBest;
    return throughU > childBest ? throughU : childBest;
}

int dfsHeight(TreeArena &t, int u, int &bestDiameter) {
    if (u == -1) return 0;
    int lh = dfsHeight(t, t.left[u], bestDiameter);
    int rh = dfsHeight(t, t.right[u], bestDiameter);
    if (lh + rh > bestDiameter) bestDiameter = lh + rh;
    return 1 + (lh > rh ? lh : rh);
}

// Approach 2 (Fastest Optimal): Single-Pass Bottom-Up Postorder DFS — O(n) time, O(h) space
int diameterBottomUp(TreeArena &t, int root) {
    int best = 0;
    dfsHeight(t, root, best);
    return best;
}

int main() {
    TreeArena emptyTree;
    assert(diameterTopDown(emptyTree, -1) == 0);
    assert(diameterBottomUp(emptyTree, -1) == 0);

    TreeArena single;
    int s0 = single.newNode(42);
    assert(diameterTopDown(single, s0) == 0);
    assert(diameterBottomUp(single, s0) == 0);

    TreeArena t;
    int n1 = t.newNode(1);
    int n2 = t.newNode(2);
    int n3 = t.newNode(3);
    int n4 = t.newNode(4);
    int n5 = t.newNode(5);
    t.left[n1] = n2;
    t.right[n1] = n3;
    t.left[n2] = n4;
    t.right[n2] = n5;
    assert(diameterTopDown(t, n1) == 3);
    assert(diameterBottomUp(t, n1) == 3);

    // Off-root diameter: long path purely inside left subtree
    TreeArena offRoot;
    int r = offRoot.newNode(1);
    int a = offRoot.newNode(2);
    int b1 = offRoot.newNode(3);
    int b2 = offRoot.newNode(4);
    int c1 = offRoot.newNode(5);
    int c2 = offRoot.newNode(6);
    offRoot.left[r] = a;
    offRoot.left[a] = b1;
    offRoot.right[a] = b2;
    offRoot.left[b1] = c1;
    offRoot.right[b2] = c2;
    assert(diameterTopDown(offRoot, r) == 4);
    assert(diameterBottomUp(offRoot, r) == 4);

    cout << "LC #543 Diameter of Binary Tree: TopDown & BottomUp passed\n";
    return 0;
}
