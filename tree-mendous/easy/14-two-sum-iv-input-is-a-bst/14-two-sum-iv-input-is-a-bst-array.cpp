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

void inOrder(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    inOrder(t, t.left[u], out, len);
    out[len++] = t.val[u];
    inOrder(t, t.right[u], out, len);
}

bool findTargetFlatten(RawTree &t, int root, int k) {
    int nums[MAX_NODES];
    int len = 0;
    inOrder(t, root, nums, len);
    int l = 0, r = len - 1;
    while (l < r) {
        long long sum = (long long)nums[l] + nums[r];
        if (sum == k) return true;
        if (sum < k) l++;
        else r--;
    }
    return false;
}

struct RawBSTIter {
    int st[MAX_NODES];
    int top;
    bool forward;

    void pushSpine(RawTree &t, int u) {
        while (u != -1) {
            st[top++] = u;
            u = forward ? t.left[u] : t.right[u];
        }
    }

    void init(RawTree &t, int root, bool isForward) {
        top = 0;
        forward = isForward;
        pushSpine(t, root);
    }

    int next(RawTree &t) {
        int u = st[--top];
        pushSpine(t, forward ? t.right[u] : t.left[u]);
        return t.val[u];
    }
};

bool findTargetDualIterators(RawTree &t, int root, int k) {
    if (root == -1) return false;
    RawBSTIter fwd, bwd;
    fwd.init(t, root, true);
    bwd.init(t, root, false);

    int lo = fwd.next(t);
    int hi = bwd.next(t);
    while (lo < hi) {
        long long sum = (long long)lo + hi;
        if (sum == k) return true;
        if (sum < k) lo = fwd.next(t);
        else hi = bwd.next(t);
    }
    return false;
}

int main() {
    RawTree t;
    t.init();
    int n5 = t.newNode(5);
    int n3 = t.newNode(3);
    int n6 = t.newNode(6);
    t.left[n5] = n3;
    t.right[n5] = n6;
    t.left[n3] = t.newNode(2);
    t.right[n3] = t.newNode(4);
    t.right[n6] = t.newNode(7);

    assert(findTargetFlatten(t, n5, 9));
    assert(findTargetDualIterators(t, n5, 9));
    assert(!findTargetFlatten(t, n5, 28));
    assert(!findTargetDualIterators(t, n5, 28));
    assert(!findTargetDualIterators(t, -1, 5));

    cout << "LC #653 Two Sum IV (raw array): passed\n";
    return 0;
}
