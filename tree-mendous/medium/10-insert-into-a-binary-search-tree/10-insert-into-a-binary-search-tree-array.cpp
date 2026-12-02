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

int insertBSTRecursive(RawTree &t, int u, int val) {
    if (u == -1) return t.newNode(val);
    if (val < t.val[u]) t.left[u] = insertBSTRecursive(t, t.left[u], val);
    else if (val > t.val[u]) t.right[u] = insertBSTRecursive(t, t.right[u], val);
    return u;
}

int insertBSTIterative(RawTree &t, int root, int val) {
    if (root == -1) return t.newNode(val);
    int curr = root;
    int prev = -1;
    while (curr != -1) {
        prev = curr;
        if (val == t.val[curr]) return root;
        curr = (val < t.val[curr]) ? t.left[curr] : t.right[curr];
    }
    int n = t.newNode(val);
    if (val < t.val[prev]) t.left[prev] = n;
    else t.right[prev] = n;
    return root;
}

void inOrder(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    inOrder(t, t.left[u], out, len);
    out[len++] = t.val[u];
    inOrder(t, t.right[u], out, len);
}

int main() {
    int vals[6] = {4, 2, 7, 1, 3, 5};
    int exp[6] = {1, 2, 3, 4, 5, 7};

    RawTree t1, t2;
    t1.init();
    t2.init();
    int r1 = -1, r2 = -1;
    for (int i = 0; i < 6; i++) {
        r1 = insertBSTRecursive(t1, r1, vals[i]);
        r2 = insertBSTIterative(t2, r2, vals[i]);
    }

    int o1[16], o2[16];
    int l1 = 0, l2 = 0;
    inOrder(t1, r1, o1, l1);
    inOrder(t2, r2, o2, l2);
    assert(l1 == 6 && l2 == 6);
    for (int i = 0; i < 6; i++) {
        assert(o1[i] == exp[i]);
        assert(o2[i] == exp[i]);
    }

    cout << "LC #701 Insert into a BST (raw array): passed\n";
    return 0;
}
