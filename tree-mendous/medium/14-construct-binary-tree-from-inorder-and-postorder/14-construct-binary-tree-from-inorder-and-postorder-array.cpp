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

int buildLinearHelper(RawTree &t, int in[], int post[], int &postIdx, int inL, int inR) {
    if (inL > inR) return -1;
    int rootVal = post[postIdx--];
    int root = t.newNode(rootVal);
    int mid = inL;
    while (mid <= inR && in[mid] != rootVal) mid++;
    t.right[root] = buildLinearHelper(t, in, post, postIdx, mid + 1, inR);
    t.left[root] = buildLinearHelper(t, in, post, postIdx, inL, mid - 1);
    return root;
}

int buildInPostLinear(RawTree &t, int in[], int post[], int n) {
    int postIdx = n - 1;
    return buildLinearHelper(t, in, post, postIdx, 0, n - 1);
}

int buildRevStopHelper(RawTree &t, int in[], int post[],
                       int &inIdx, int &postIdx, bool hasStop, int stopVal) {
    if (postIdx < 0) return -1;
    if (hasStop && in[inIdx] == stopVal) {
        inIdx--;
        return -1;
    }
    int rootVal = post[postIdx--];
    int root = t.newNode(rootVal);
    t.right[root] = buildRevStopHelper(t, in, post, inIdx, postIdx, true, rootVal);
    t.left[root] = buildRevStopHelper(t, in, post, inIdx, postIdx, hasStop, stopVal);
    return root;
}

int buildInPostStopBoundary(RawTree &t, int in[], int post[], int n) {
    int inIdx = n - 1;
    int postIdx = n - 1;
    return buildRevStopHelper(t, in, post, inIdx, postIdx, false, 0);
}

void preOrder(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    out[len++] = t.val[u];
    preOrder(t, t.left[u], out, len);
    preOrder(t, t.right[u], out, len);
}

int main() {
    int in1[5] = {9, 3, 15, 20, 7};
    int post1[5] = {9, 15, 7, 20, 3};
    int expPre[5] = {3, 9, 20, 15, 7};

    RawTree t1, t2;
    t1.init();
    t2.init();
    int r1 = buildInPostLinear(t1, in1, post1, 5);
    int r2 = buildInPostStopBoundary(t2, in1, post1, 5);

    int o1[16], o2[16];
    int l1 = 0, l2 = 0;
    preOrder(t1, r1, o1, l1);
    preOrder(t2, r2, o2, l2);
    assert(l1 == 5 && l2 == 5);
    for (int i = 0; i < 5; i++) {
        assert(o1[i] == expPre[i]);
        assert(o2[i] == expPre[i]);
    }

    cout << "LC #106 Construct Binary Tree (In+Post, raw array): passed\n";
    return 0;
}
