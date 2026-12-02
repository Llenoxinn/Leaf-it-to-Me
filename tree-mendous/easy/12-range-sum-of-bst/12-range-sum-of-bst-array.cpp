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

void inorderSumHelper(RawTree &t, int u, int low, int high, int &total) {
    if (u == -1) return;
    inorderSumHelper(t, t.left[u], low, high, total);
    if (t.val[u] >= low && t.val[u] <= high) total += t.val[u];
    inorderSumHelper(t, t.right[u], low, high, total);
}

int rangeSumInorder(RawTree &t, int root, int low, int high) {
    int total = 0;
    inorderSumHelper(t, root, low, high, total);
    return total;
}

int rangeSumPrunedStack(RawTree &t, int root, int low, int high) {
    if (root == -1) return 0;
    int st[MAX_NODES];
    int top = 0;
    st[top++] = root;
    int total = 0;
    while (top > 0) {
        int u = st[--top];
        if (t.val[u] >= low && t.val[u] <= high) total += t.val[u];
        if (t.val[u] > low && t.left[u] != -1) st[top++] = t.left[u];
        if (t.val[u] < high && t.right[u] != -1) st[top++] = t.right[u];
    }
    return total;
}

int main() {
    RawTree t;
    t.init();
    int n10 = t.newNode(10);
    int n5 = t.newNode(5);
    int n15 = t.newNode(15);
    t.left[n10] = n5;
    t.right[n10] = n15;
    t.left[n5] = t.newNode(3);
    t.right[n5] = t.newNode(7);
    t.right[n15] = t.newNode(18);

    assert(rangeSumInorder(t, n10, 7, 15) == 32);
    assert(rangeSumPrunedStack(t, n10, 7, 15) == 32);
    assert(rangeSumPrunedStack(t, n10, 6, 10) == 17);
    assert(rangeSumPrunedStack(t, -1, 0, 100) == 0);

    cout << "LC #938 Range Sum of BST (raw array): passed\n";
    return 0;
}
