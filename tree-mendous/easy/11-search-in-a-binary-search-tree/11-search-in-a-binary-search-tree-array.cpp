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

int searchBSTRecursive(RawTree &t, int u, int target) {
    if (u == -1 || t.val[u] == target) return u;
    if (target < t.val[u]) return searchBSTRecursive(t, t.left[u], target);
    return searchBSTRecursive(t, t.right[u], target);
}

int searchBSTIterative(RawTree &t, int root, int target) {
    int curr = root;
    while (curr != -1) {
        if (t.val[curr] == target) return curr;
        curr = (target < t.val[curr]) ? t.left[curr] : t.right[curr];
    }
    return -1;
}

int main() {
    RawTree t;
    t.init();
    int n4 = t.newNode(4);
    int n2 = t.newNode(2);
    int n7 = t.newNode(7);
    int n1 = t.newNode(1);
    int n3 = t.newNode(3);
    t.left[n4] = n2;
    t.right[n4] = n7;
    t.left[n2] = n1;
    t.right[n2] = n3;

    assert(searchBSTRecursive(t, n4, 2) == n2);
    assert(searchBSTIterative(t, n4, 2) == n2);
    assert(searchBSTRecursive(t, n4, 5) == -1);
    assert(searchBSTIterative(t, n4, 5) == -1);
    assert(searchBSTIterative(t, -1, 1) == -1);

    cout << "LC #700 Search in a BST (raw array): passed\n";
    return 0;
}
