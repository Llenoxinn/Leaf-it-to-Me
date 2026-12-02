#include <cassert>
#include <climits>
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

struct GoodFrame {
    int u;
    int maxSoFar;
};

int goodDFS(RawTree &t, int u, int maxSoFar) {
    if (u == -1) return 0;
    int good = (t.val[u] >= maxSoFar) ? 1 : 0;
    int nextMax = (t.val[u] > maxSoFar) ? t.val[u] : maxSoFar;
    return good + goodDFS(t, t.left[u], nextMax) + goodDFS(t, t.right[u], nextMax);
}

int goodNodesDFS(RawTree &t, int root) {
    return goodDFS(t, root, INT_MIN);
}

int goodNodesIterative(RawTree &t, int root) {
    if (root == -1) return 0;
    GoodFrame st[MAX_NODES];
    int top = 0;
    st[top++] = {root, INT_MIN};
    int total = 0;
    while (top > 0) {
        GoodFrame f = st[--top];
        if (t.val[f.u] >= f.maxSoFar) total++;
        int nextMax = (t.val[f.u] > f.maxSoFar) ? t.val[f.u] : f.maxSoFar;
        if (t.right[f.u] != -1) st[top++] = {t.right[f.u], nextMax};
        if (t.left[f.u] != -1) st[top++] = {t.left[f.u], nextMax};
    }
    return total;
}

int main() {
    RawTree t;
    t.init();
    int n3 = t.newNode(3);
    int n1 = t.newNode(1);
    int n4 = t.newNode(4);
    t.left[n3] = n1;
    t.right[n3] = n4;
    t.left[n1] = t.newNode(3);
    t.left[n4] = t.newNode(1);
    t.right[n4] = t.newNode(5);

    assert(goodNodesDFS(t, n3) == 4);
    assert(goodNodesIterative(t, n3) == 4);
    assert(goodNodesIterative(t, -1) == 0);

    cout << "LC #1448 Count Good Nodes (raw array): passed\n";
    return 0;
}
