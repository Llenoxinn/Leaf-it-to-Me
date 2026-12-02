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

struct BuildFrame {
    int parent;
    bool isLeft;
    int lo;
    int hi;
};

int buildBSTRec(RawTree &t, int nums[], int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    int u = t.newNode(nums[mid]);
    t.left[u] = buildBSTRec(t, nums, lo, mid - 1);
    t.right[u] = buildBSTRec(t, nums, mid + 1, hi);
    return u;
}

int sortedArrayToBSTIterative(RawTree &t, int nums[], int n) {
    if (n == 0) return -1;
    BuildFrame st[MAX_NODES];
    int top = 0;
    int root = -1;
    st[top++] = {-1, false, 0, n - 1};

    while (top > 0) {
        BuildFrame f = st[--top];
        if (f.lo > f.hi) continue;
        int mid = f.lo + (f.hi - f.lo) / 2;
        int u = t.newNode(nums[mid]);
        if (f.parent == -1) root = u;
        else if (f.isLeft) t.left[f.parent] = u;
        else t.right[f.parent] = u;

        st[top++] = {u, false, mid + 1, f.hi};
        st[top++] = {u, true, f.lo, mid - 1};
    }
    return root;
}

int checkBalanced(RawTree &t, int u) {
    if (u == -1) return 0;
    int lh = checkBalanced(t, t.left[u]);
    int rh = checkBalanced(t, t.right[u]);
    if (lh == -1 || rh == -1 || abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
}

void inOrder(RawTree &t, int u, int out[], int &outLen) {
    if (u == -1) return;
    inOrder(t, t.left[u], out, outLen);
    out[outLen++] = t.val[u];
    inOrder(t, t.right[u], out, outLen);
}

int main() {
    int nums[5] = {-10, -3, 0, 5, 9};

    RawTree t1;
    t1.init();
    int r1 = buildBSTRec(t1, nums, 0, 4);
    assert(checkBalanced(t1, r1) != -1);
    int out1[16];
    int len1 = 0;
    inOrder(t1, r1, out1, len1);
    assert(len1 == 5);
    for (int i = 0; i < 5; i++) assert(out1[i] == nums[i]);

    RawTree t2;
    t2.init();
    int r2 = sortedArrayToBSTIterative(t2, nums, 5);
    assert(checkBalanced(t2, r2) != -1);
    int out2[16];
    int len2 = 0;
    inOrder(t2, r2, out2, len2);
    assert(len2 == 5);
    for (int i = 0; i < 5; i++) assert(out2[i] == nums[i]);

    RawTree tEmpty;
    tEmpty.init();
    assert(sortedArrayToBSTIterative(tEmpty, nums, 0) == -1);

    cout << "LC #108 Sorted Array to BST (raw array): passed\n";
    return 0;
}
