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

void collectNodes(RawTree &t, int u, int nodes[], int &len) {
    if (u == -1) return;
    collectNodes(t, t.left[u], nodes, len);
    nodes[len++] = u;
    collectNodes(t, t.right[u], nodes, len);
}

int buildMid(RawTree &t, int nodes[], int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    int u = nodes[mid];
    t.left[u] = buildMid(t, nodes, lo, mid - 1);
    t.right[u] = buildMid(t, nodes, mid + 1, hi);
    return u;
}

int balanceBSTRebuild(RawTree &t, int root) {
    int nodes[MAX_NODES];
    int len = 0;
    collectNodes(t, root, nodes, len);
    if (len == 0) return -1;
    return buildMid(t, nodes, 0, len - 1);
}

int makeVine(RawTree &t, int root, int &nodeCount) {
    int head = root;
    int prev = -1;
    int curr = head;
    nodeCount = 0;
    while (curr != -1) {
        if (t.left[curr] != -1) {
            int child = t.left[curr];
            t.left[curr] = t.right[child];
            t.right[child] = curr;
            curr = child;
            if (prev == -1) head = child;
            else t.right[prev] = child;
        } else {
            nodeCount++;
            prev = curr;
            curr = t.right[curr];
        }
    }
    return head;
}

int compressSpine(RawTree &t, int head, int rotCount) {
    int prev = -1;
    int curr = head;
    for (int i = 0; i < rotCount; i++) {
        int child = t.right[curr];
        t.right[curr] = t.left[child];
        t.left[child] = curr;
        if (prev == -1) head = child;
        else t.right[prev] = child;
        prev = child;
        curr = t.right[child];
    }
    return head;
}

int balanceBSTDSW(RawTree &t, int root) {
    if (root == -1) return -1;
    int n = 0;
    int head = makeVine(t, root, n);
    int pow2 = 1;
    while (pow2 <= n + 1) pow2 *= 2;
    int m = (pow2 / 2) - 1;
    head = compressSpine(t, head, n - m);
    while (m > 1) {
        m /= 2;
        head = compressSpine(t, head, m);
    }
    return head;
}

int checkBalanced(RawTree &t, int u) {
    if (u == -1) return 0;
    int lh = checkBalanced(t, t.left[u]);
    int rh = checkBalanced(t, t.right[u]);
    if (lh == -1 || rh == -1 || abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
}

void inOrderVals(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    inOrderVals(t, t.left[u], out, len);
    out[len++] = t.val[u];
    inOrderVals(t, t.right[u], out, len);
}

int main() {
    RawTree t1, t2;
    t1.init();
    t2.init();
    int r1 = -1, p1 = -1, r2 = -1, p2 = -1;
    for (int i = 1; i <= 10; i++) {
        int a = t1.newNode(i);
        int b = t2.newNode(i);
        if (r1 == -1) r1 = a; else t1.right[p1] = a;
        if (r2 == -1) r2 = b; else t2.right[p2] = b;
        p1 = a; p2 = b;
    }

    r1 = balanceBSTRebuild(t1, r1);
    r2 = balanceBSTDSW(t2, r2);
    assert(checkBalanced(t1, r1) != -1);
    assert(checkBalanced(t2, r2) != -1);

    int o1[16], o2[16];
    int l1 = 0, l2 = 0;
    inOrderVals(t1, r1, o1, l1);
    inOrderVals(t2, r2, o2, l2);
    assert(l1 == 10 && l2 == 10);
    for (int i = 0; i < 10; i++) assert(o1[i] == i + 1 && o2[i] == i + 1);

    cout << "LC #1382 Balance a BST (raw array): passed\n";
    return 0;
}
