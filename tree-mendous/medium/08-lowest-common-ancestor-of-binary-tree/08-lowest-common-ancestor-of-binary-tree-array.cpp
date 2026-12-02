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

bool findPath(RawTree &t, int u, int target, int path[], int &len) {
    if (u == -1) return false;
    path[len++] = u;
    if (u == target) return true;
    if (findPath(t, t.left[u], target, path, len) ||
        findPath(t, t.right[u], target, path, len)) {
        return true;
    }
    len--;
    return false;
}

int lcaPathMatch(RawTree &t, int root, int p, int q) {
    int pathP[MAX_NODES], pathQ[MAX_NODES];
    int lenP = 0, lenQ = 0;
    if (!findPath(t, root, p, pathP, lenP) || !findPath(t, root, q, pathQ, lenQ)) {
        return -1;
    }
    int i = 0;
    while (i < lenP && i < lenQ && pathP[i] == pathQ[i]) i++;
    return pathP[i - 1];
}

int lcaPostorder(RawTree &t, int u, int p, int q) {
    if (u == -1 || u == p || u == q) return u;
    int leftRes = lcaPostorder(t, t.left[u], p, q);
    int rightRes = lcaPostorder(t, t.right[u], p, q);
    if (leftRes != -1 && rightRes != -1) return u;
    return leftRes != -1 ? leftRes : rightRes;
}

int main() {
    RawTree t;
    t.init();
    int n3 = t.newNode(3);
    int n5 = t.newNode(5);
    int n1 = t.newNode(1);
    int n6 = t.newNode(6);
    int n2 = t.newNode(2);
    int n0 = t.newNode(0);
    int n8 = t.newNode(8);
    int n7 = t.newNode(7);
    int n4 = t.newNode(4);

    t.left[n3] = n5; t.right[n3] = n1;
    t.left[n5] = n6; t.right[n5] = n2;
    t.left[n2] = n7; t.right[n2] = n4;
    t.left[n1] = n0; t.right[n1] = n8;

    assert(lcaPathMatch(t, n3, n5, n1) == n3);
    assert(lcaPostorder(t, n3, n5, n1) == n3);
    assert(lcaPathMatch(t, n3, n5, n4) == n5);
    assert(lcaPostorder(t, n3, n5, n4) == n5);
    assert(lcaPathMatch(t, n3, n6, n4) == n5);
    assert(lcaPostorder(t, n3, n6, n4) == n5);

    cout << "LC #236 LCA of a Binary Tree (raw array): passed\n";
    return 0;
}
