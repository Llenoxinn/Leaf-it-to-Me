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

int buildLinearHelper(RawTree &t, int pre[], int in[], int &preIdx, int inL, int inR) {
    if (inL > inR) return -1;
    int rootVal = pre[preIdx++];
    int root = t.newNode(rootVal);
    int mid = inL;
    while (mid <= inR && in[mid] != rootVal) mid++;
    t.left[root] = buildLinearHelper(t, pre, in, preIdx, inL, mid - 1);
    t.right[root] = buildLinearHelper(t, pre, in, preIdx, mid + 1, inR);
    return root;
}

int buildTreeLinear(RawTree &t, int pre[], int in[], int n) {
    int preIdx = 0;
    return buildLinearHelper(t, pre, in, preIdx, 0, n - 1);
}

int buildStopHelper(RawTree &t, int pre[], int in[], int n,
                    int &preIdx, int &inIdx, bool hasStop, int stopVal) {
    if (preIdx >= n) return -1;
    if (hasStop && in[inIdx] == stopVal) {
        inIdx++;
        return -1;
    }
    int rootVal = pre[preIdx++];
    int root = t.newNode(rootVal);
    t.left[root] = buildStopHelper(t, pre, in, n, preIdx, inIdx, true, rootVal);
    t.right[root] = buildStopHelper(t, pre, in, n, preIdx, inIdx, hasStop, stopVal);
    return root;
}

int buildTreeStopBoundary(RawTree &t, int pre[], int in[], int n) {
    int preIdx = 0;
    int inIdx = 0;
    return buildStopHelper(t, pre, in, n, preIdx, inIdx, false, 0);
}

void postOrder(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    postOrder(t, t.left[u], out, len);
    postOrder(t, t.right[u], out, len);
    out[len++] = t.val[u];
}

int main() {
    int pre[5] = {3, 9, 20, 15, 7};
    int in[5] = {9, 3, 15, 20, 7};
    int expPost[5] = {9, 15, 7, 20, 3};

    RawTree t1, t2;
    t1.init();
    t2.init();
    int r1 = buildTreeLinear(t1, pre, in, 5);
    int r2 = buildTreeStopBoundary(t2, pre, in, 5);

    int out1[16], out2[16];
    int len1 = 0, len2 = 0;
    postOrder(t1, r1, out1, len1);
    postOrder(t2, r2, out2, len2);
    assert(len1 == 5 && len2 == 5);
    for (int i = 0; i < 5; i++) {
        assert(out1[i] == expPost[i]);
        assert(out2[i] == expPost[i]);
    }

    cout << "LC #105 Construct Binary Tree (Pre+In, raw array): passed\n";
    return 0;
}
