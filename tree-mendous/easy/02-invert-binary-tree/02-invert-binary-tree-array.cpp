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

struct RawQueue {
    int data[MAX_NODES];
    int head;
    int tail;
    int sz;

    void init() {
        head = 0;
        tail = 0;
        sz = 0;
    }

    bool empty() { return sz == 0; }

    void push(int x) {
        data[tail] = x;
        tail = (tail + 1) % MAX_NODES;
        sz++;
    }

    int pop() {
        int x = data[head];
        head = (head + 1) % MAX_NODES;
        sz--;
        return x;
    }
};

int invertTreeDFS(RawTree &t, int u) {
    if (u == -1) return -1;
    int tmp = t.left[u];
    t.left[u] = t.right[u];
    t.right[u] = tmp;
    invertTreeDFS(t, t.left[u]);
    invertTreeDFS(t, t.right[u]);
    return u;
}

int invertTreeBFS(RawTree &t, int root) {
    if (root == -1) return -1;
    RawQueue q;
    q.init();
    q.push(root);
    while (!q.empty()) {
        int curr = q.pop();
        int tmp = t.left[curr];
        t.left[curr] = t.right[curr];
        t.right[curr] = tmp;
        if (t.left[curr] != -1) q.push(t.left[curr]);
        if (t.right[curr] != -1) q.push(t.right[curr]);
    }
    return root;
}

void inOrder(RawTree &t, int u, int out[], int &outLen) {
    if (u == -1) return;
    inOrder(t, t.left[u], out, outLen);
    out[outLen++] = t.val[u];
    inOrder(t, t.right[u], out, outLen);
}

int main() {
    RawTree emptyTree;
    emptyTree.init();
    assert(invertTreeDFS(emptyTree, -1) == -1);
    assert(invertTreeBFS(emptyTree, -1) == -1);

    RawTree t;
    t.init();
    int n4 = t.newNode(4);
    int n2 = t.newNode(2);
    int n7 = t.newNode(7);
    int n1 = t.newNode(1);
    int n3 = t.newNode(3);
    int n6 = t.newNode(6);
    int n9 = t.newNode(9);
    t.left[n4] = n2;
    t.right[n4] = n7;
    t.left[n2] = n1;
    t.right[n2] = n3;
    t.left[n7] = n6;
    t.right[n7] = n9;

    invertTreeDFS(t, n4);
    int out1[16];
    int len1 = 0;
    inOrder(t, n4, out1, len1);
    int exp1[7] = {9, 7, 6, 4, 3, 2, 1};
    assert(len1 == 7);
    for (int i = 0; i < 7; i++) assert(out1[i] == exp1[i]);

    invertTreeBFS(t, n4);
    int out2[16];
    int len2 = 0;
    inOrder(t, n4, out2, len2);
    int exp2[7] = {1, 2, 3, 4, 6, 7, 9};
    assert(len2 == 7);
    for (int i = 0; i < 7; i++) assert(out2[i] == exp2[i]);

    cout << "LC #226 Invert Binary Tree (raw array): passed\n";
    return 0;
}
