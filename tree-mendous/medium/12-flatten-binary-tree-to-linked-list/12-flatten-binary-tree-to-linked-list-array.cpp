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

void revPostDFS(RawTree &t, int u, int &prev) {
    if (u == -1) return;
    revPostDFS(t, t.right[u], prev);
    revPostDFS(t, t.left[u], prev);
    t.right[u] = prev;
    t.left[u] = -1;
    prev = u;
}

void flattenReversePostorder(RawTree &t, int root) {
    int prev = -1;
    revPostDFS(t, root, prev);
}

void flattenMorrisO1(RawTree &t, int root) {
    int curr = root;
    while (curr != -1) {
        if (t.left[curr] != -1) {
            int pred = t.left[curr];
            while (t.right[pred] != -1) pred = t.right[pred];
            t.right[pred] = t.right[curr];
            t.right[curr] = t.left[curr];
            t.left[curr] = -1;
        }
        curr = t.right[curr];
    }
}

int buildSample(RawTree &t) {
    t.init();
    int n1 = t.newNode(1);
    int n2 = t.newNode(2);
    int n5 = t.newNode(5);
    t.left[n1] = n2;
    t.right[n1] = n5;
    t.left[n2] = t.newNode(3);
    t.right[n2] = t.newNode(4);
    t.right[n5] = t.newNode(6);
    return n1;
}

void verifyChain(RawTree &t, int root, int exp[], int expLen) {
    int curr = root;
    int idx = 0;
    while (curr != -1) {
        assert(t.left[curr] == -1);
        assert(idx < expLen && t.val[curr] == exp[idx]);
        idx++;
        curr = t.right[curr];
    }
    assert(idx == expLen);
}

int main() {
    int exp[6] = {1, 2, 3, 4, 5, 6};

    RawTree t1, t2;
    int r1 = buildSample(t1);
    int r2 = buildSample(t2);
    flattenReversePostorder(t1, r1);
    flattenMorrisO1(t2, r2);
    verifyChain(t1, r1, exp, 6);
    verifyChain(t2, r2, exp, 6);

    cout << "LC #114 Flatten Binary Tree (raw array): passed\n";
    return 0;
}
