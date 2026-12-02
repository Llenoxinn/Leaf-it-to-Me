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

int lcaBSTRecursive(RawTree &t, int curr, int p, int q) {
    if (curr == -1) return -1;
    if (t.val[p] < t.val[curr] && t.val[q] < t.val[curr]) {
        return lcaBSTRecursive(t, t.left[curr], p, q);
    }
    if (t.val[p] > t.val[curr] && t.val[q] > t.val[curr]) {
        return lcaBSTRecursive(t, t.right[curr], p, q);
    }
    return curr;
}

int lcaBSTIterative(RawTree &t, int root, int p, int q) {
    int curr = root;
    int pVal = t.val[p];
    int qVal = t.val[q];
    while (curr != -1) {
        if (pVal < t.val[curr] && qVal < t.val[curr]) {
            curr = t.left[curr];
        } else if (pVal > t.val[curr] && qVal > t.val[curr]) {
            curr = t.right[curr];
        } else {
            return curr;
        }
    }
    return -1;
}

int main() {
    RawTree t;
    t.init();
    int n6 = t.newNode(6);
    int n2 = t.newNode(2);
    int n8 = t.newNode(8);
    int n0 = t.newNode(0);
    int n4 = t.newNode(4);
    int n3 = t.newNode(3);
    int n5 = t.newNode(5);
    int n7 = t.newNode(7);
    int n9 = t.newNode(9);
    t.left[n6] = n2;
    t.right[n6] = n8;
    t.left[n2] = n0;
    t.right[n2] = n4;
    t.left[n4] = n3;
    t.right[n4] = n5;
    t.left[n8] = n7;
    t.right[n8] = n9;

    assert(lcaBSTRecursive(t, n6, n2, n8) == n6);
    assert(lcaBSTIterative(t, n6, n2, n8) == n6);
    assert(lcaBSTRecursive(t, n6, n2, n4) == n2);
    assert(lcaBSTIterative(t, n6, n2, n4) == n2);
    assert(lcaBSTRecursive(t, n6, n3, n5) == n4);
    assert(lcaBSTIterative(t, n6, n3, n5) == n4);

    cout << "LC #235 LCA of a BST (raw array): passed\n";
    return 0;
}
