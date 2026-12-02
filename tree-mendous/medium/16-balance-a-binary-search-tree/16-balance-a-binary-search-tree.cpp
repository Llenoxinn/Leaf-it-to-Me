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

void collectNodes(TreeArena &t, int u, vector<int> &nodes) {
    if (u == -1) return;
    collectNodes(t, t.left[u], nodes);
    nodes.push_back(u);
    collectNodes(t, t.right[u], nodes);
}

int buildMid(TreeArena &t, vector<int> &nodes, int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    int u = nodes[mid];
    t.left[u] = buildMid(t, nodes, lo, mid - 1);
    t.right[u] = buildMid(t, nodes, mid + 1, hi);
    return u;
}

// Approach 1: Inorder Extract + Midpoint Rebuild — O(n) time, O(n) space
int balanceBSTRebuild(TreeArena &t, int root) {
    vector<int> nodes;
    collectNodes(t, root, nodes);
    if (nodes.empty()) return -1;
    return buildMid(t, nodes, 0, (int)nodes.size() - 1);
}

int makeVine(TreeArena &t, int root, int &nodeCount) {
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

int compressSpine(TreeArena &t, int head, int rotCount) {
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

// Approach 2 (Fastest O(1)-Space): Day-Stout-Warren (DSW) Vine-Compression — O(n) time, O(1) aux space
int balanceBSTDSW(TreeArena &t, int root) {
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

int checkBalanced(TreeArena &t, int u) {
    if (u == -1) return 0;
    int lh = checkBalanced(t, t.left[u]);
    int rh = checkBalanced(t, t.right[u]);
    if (lh == -1 || rh == -1 || abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
}

void inOrderVals(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrderVals(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrderVals(t, t.right[u], out);
}

int buildSkewedChain(TreeArena &t, int n) {
    int root = -1;
    int prev = -1;
    for (int i = 1; i <= n; i++) {
        int node = t.newNode(i * 10);
        if (root == -1) root = node;
        else t.right[prev] = node;
        prev = node;
    }
    return root;
}

int main() {
    for (int n = 1; n <= 15; n++) {
        TreeArena t1, t2;
        int r1 = buildSkewedChain(t1, n);
        int r2 = buildSkewedChain(t2, n);

        r1 = balanceBSTRebuild(t1, r1);
        r2 = balanceBSTDSW(t2, r2);

        assert(checkBalanced(t1, r1) != -1);
        assert(checkBalanced(t2, r2) != -1);

        vector<int> o1, o2;
        inOrderVals(t1, r1, o1);
        inOrderVals(t2, r2, o2);
        assert((int)o1.size() == n && o1 == o2);
        for (int i = 0; i < n; i++) assert(o1[i] == (i + 1) * 10);
    }

    // Zigzag unbalanced BST test
    TreeArena zig;
    int n50 = zig.newNode(50), n10 = zig.newNode(10), n40 = zig.newNode(40);
    int n20 = zig.newNode(20), n30 = zig.newNode(30);
    zig.left[n50] = n10;
    zig.right[n10] = n40;
    zig.left[n40] = n20;
    zig.right[n20] = n30;
    int rZig = balanceBSTDSW(zig, n50);
    assert(checkBalanced(zig, rZig) != -1);
    vector<int> outZig;
    inOrderVals(zig, rZig, outZig);
    vector<int> expZig = {10, 20, 30, 40, 50};
    assert(outZig == expZig);

    cout << "LC #1382 Balance a BST: Rebuild & DSW passed\n";
    return 0;
}
