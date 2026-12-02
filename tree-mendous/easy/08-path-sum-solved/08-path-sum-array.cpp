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

struct PathFrame {
    int u;
    int rem;
};

bool hasPathSumDFS(RawTree &t, int u, int targetSum) {
    if (u == -1) return false;
    if (t.left[u] == -1 && t.right[u] == -1) {
        return t.val[u] == targetSum;
    }
    int rem = targetSum - t.val[u];
    return hasPathSumDFS(t, t.left[u], rem) || hasPathSumDFS(t, t.right[u], rem);
}

bool hasPathSumIterative(RawTree &t, int root, int targetSum) {
    if (root == -1) return false;
    PathFrame st[MAX_NODES];
    int top = 0;
    st[top++] = {root, targetSum};
    while (top > 0) {
        PathFrame f = st[--top];
        if (t.left[f.u] == -1 && t.right[f.u] == -1) {
            if (t.val[f.u] == f.rem) return true;
            continue;
        }
        int nextRem = f.rem - t.val[f.u];
        if (t.right[f.u] != -1) st[top++] = {t.right[f.u], nextRem};
        if (t.left[f.u] != -1) st[top++] = {t.left[f.u], nextRem};
    }
    return false;
}

int main() {
    RawTree t;
    t.init();
    int n5 = t.newNode(5);
    int n4l = t.newNode(4);
    int n8 = t.newNode(8);
    int n11 = t.newNode(11);
    int n7 = t.newNode(7);
    int n2 = t.newNode(2);
    int n13 = t.newNode(13);
    int n4r = t.newNode(4);
    int n1 = t.newNode(1);
    t.left[n5] = n4l;
    t.right[n5] = n8;
    t.left[n4l] = n11;
    t.left[n11] = n7;
    t.right[n11] = n2;
    t.left[n8] = n13;
    t.right[n8] = n4r;
    t.right[n4r] = n1;

    assert(hasPathSumDFS(t, n5, 22));
    assert(hasPathSumIterative(t, n5, 22));
    assert(!hasPathSumDFS(t, -1, 0));
    assert(!hasPathSumIterative(t, -1, 0));

    RawTree trap;
    trap.init();
    int t1 = trap.newNode(1);
    trap.left[t1] = trap.newNode(2);
    assert(!hasPathSumDFS(trap, t1, 1));
    assert(!hasPathSumIterative(trap, t1, 1));

    cout << "LC #112 Path Sum (raw array): passed\n";
    return 0;
}
