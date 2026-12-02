#include <cassert>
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

int nodeHeight(RawTree &t, int u) {
    if (u == -1) return 0;
    int lh = nodeHeight(t, t.left[u]);
    int rh = nodeHeight(t, t.right[u]);
    return 1 + (lh > rh ? lh : rh);
}

int diameterTopDown(RawTree &t, int u) {
    if (u == -1) return 0;
    int throughU = nodeHeight(t, t.left[u]) + nodeHeight(t, t.right[u]);
    int leftBest = diameterTopDown(t, t.left[u]);
    int rightBest = diameterTopDown(t, t.right[u]);
    int childBest = leftBest > rightBest ? leftBest : rightBest;
    return throughU > childBest ? throughU : childBest;
}

int dfsHeight(RawTree &t, int u, int &bestDiameter) {
    if (u == -1) return 0;
    int lh = dfsHeight(t, t.left[u], bestDiameter);
    int rh = dfsHeight(t, t.right[u], bestDiameter);
    if (lh + rh > bestDiameter) bestDiameter = lh + rh;
    return 1 + (lh > rh ? lh : rh);
}

int diameterBottomUp(RawTree &t, int root) {
    int best = 0;
    dfsHeight(t, root, best);
    return best;
}

int main() {
    RawTree emptyTree;
    emptyTree.init();
    assert(diameterTopDown(emptyTree, -1) == 0);
    assert(diameterBottomUp(emptyTree, -1) == 0);

    RawTree t;
    t.init();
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

    RawTree single;
    single.init();
    int s = single.newNode(99);
    assert(diameterTopDown(single, s) == 0);
    assert(diameterBottomUp(single, s) == 0);

    cout << "LC #543 Diameter of Binary Tree (raw array): passed\n";
    return 0;
}
