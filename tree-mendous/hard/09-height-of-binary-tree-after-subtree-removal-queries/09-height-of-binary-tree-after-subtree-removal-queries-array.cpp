#include <cassert>
#include <iostream>

using namespace std;

#define MAX_NODES 512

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

void eulerDFS(RawTree &t, int u, int depth, int &timer,
              int tin[], int tout[], int depthAt[]) {
    if (u == -1) return;
    int v = t.val[u];
    timer++;
    tin[v] = timer;
    depthAt[timer] = depth;
    eulerDFS(t, t.left[u], depth + 1, timer, tin, tout, depthAt);
    eulerDFS(t, t.right[u], depth + 1, timer, tin, tout, depthAt);
    tout[v] = timer;
}

void treeQueriesEuler(RawTree &t, int root, int queries[], int qLen, int out[]) {
    int tin[MAX_NODES], tout[MAX_NODES], depthAt[MAX_NODES];
    int prefMax[MAX_NODES], sufMax[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        tin[i] = 0;
        tout[i] = 0;
        depthAt[i] = 0;
        prefMax[i] = 0;
        sufMax[i] = 0;
    }
    int timer = 0;
    eulerDFS(t, root, 0, timer, tin, tout, depthAt);

    for (int i = 1; i <= timer; i++) {
        prefMax[i] = (depthAt[i] > prefMax[i - 1]) ? depthAt[i] : prefMax[i - 1];
    }
    for (int i = timer; i >= 1; i--) {
        sufMax[i] = (depthAt[i] > sufMax[i + 1]) ? depthAt[i] : sufMax[i + 1];
    }
    for (int i = 0; i < qLen; i++) {
        int q = queries[i];
        int lBest = prefMax[tin[q] - 1];
        int rBest = sufMax[tout[q] + 1];
        out[i] = (lBest > rBest) ? lBest : rBest;
    }
}

void sweepLR(RawTree &t, int u, int depth, int &maxH, int ans[]) {
    if (u == -1) return;
    int v = t.val[u];
    if (maxH > ans[v]) ans[v] = maxH;
    if (depth > maxH) maxH = depth;
    sweepLR(t, t.left[u], depth + 1, maxH, ans);
    sweepLR(t, t.right[u], depth + 1, maxH, ans);
}

void sweepRL(RawTree &t, int u, int depth, int &maxH, int ans[]) {
    if (u == -1) return;
    int v = t.val[u];
    if (maxH > ans[v]) ans[v] = maxH;
    if (depth > maxH) maxH = depth;
    sweepRL(t, t.right[u], depth + 1, maxH, ans);
    sweepRL(t, t.left[u], depth + 1, maxH, ans);
}

void treeQueriesTwoPass(RawTree &t, int root, int queries[], int qLen, int out[]) {
    int ans[MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) ans[i] = 0;
    int maxH = 0;
    sweepLR(t, root, 0, maxH, ans);
    maxH = 0;
    sweepRL(t, root, 0, maxH, ans);
    for (int i = 0; i < qLen; i++) out[i] = ans[queries[i]];
}

int main() {
    RawTree t2;
    t2.init();
    int b5 = t2.newNode(5), b8 = t2.newNode(8), b9 = t2.newNode(9);
    int b2 = t2.newNode(2), b1 = t2.newNode(1), b3 = t2.newNode(3);
    int b7 = t2.newNode(7), b4 = t2.newNode(4), b6 = t2.newNode(6);
    t2.left[b5] = b8; t2.right[b5] = b9;
    t2.left[b8] = b2; t2.right[b8] = b1;
    t2.left[b9] = b3; t2.right[b9] = b7;
    t2.left[b2] = b4; t2.right[b2] = b6;

    int q[4] = {3, 2, 4, 8};
    int exp[4] = {3, 2, 3, 2};
    int o1[4], o2[4];
    treeQueriesEuler(t2, b5, q, 4, o1);
    treeQueriesTwoPass(t2, b5, q, 4, o2);
    for (int i = 0; i < 4; i++) {
        assert(o1[i] == exp[i]);
        assert(o2[i] == exp[i]);
    }

    cout << "LC #2458 Height After Subtree Removal (raw array): passed\n";
    return 0;
}
