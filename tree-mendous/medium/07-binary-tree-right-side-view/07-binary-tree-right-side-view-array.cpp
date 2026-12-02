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
    int size() { return sz; }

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

void rightSideViewBFS(RawTree &t, int root, int out[], int &outLen) {
    outLen = 0;
    if (root == -1) return;
    RawQueue q;
    q.init();
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            int curr = q.pop();
            if (i == levelSize - 1) out[outLen++] = t.val[curr];
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
    }
}

void dfsRightFirst(RawTree &t, int u, int depth, int out[], int &outLen) {
    if (u == -1) return;
    if (depth == outLen) out[outLen++] = t.val[u];
    dfsRightFirst(t, t.right[u], depth + 1, out, outLen);
    dfsRightFirst(t, t.left[u], depth + 1, out, outLen);
}

void rightSideViewDFS(RawTree &t, int root, int out[], int &outLen) {
    outLen = 0;
    dfsRightFirst(t, root, 0, out, outLen);
}

int main() {
    RawTree t;
    t.init();
    int n1 = t.newNode(1);
    int n2 = t.newNode(2);
    int n3 = t.newNode(3);
    int n5 = t.newNode(5);
    int n4 = t.newNode(4);
    int n7 = t.newNode(7);
    t.left[n1] = n2;
    t.right[n1] = n3;
    t.right[n2] = n5;
    t.right[n3] = n4;
    t.left[n5] = n7;

    int outBfs[16], outDfs[16];
    int lenBfs = 0, lenDfs = 0;
    rightSideViewBFS(t, n1, outBfs, lenBfs);
    rightSideViewDFS(t, n1, outDfs, lenDfs);

    int expected[4] = {1, 3, 4, 7};
    assert(lenBfs == 4 && lenDfs == 4);
    for (int i = 0; i < 4; i++) {
        assert(outBfs[i] == expected[i]);
        assert(outDfs[i] == expected[i]);
    }

    rightSideViewDFS(t, -1, outDfs, lenDfs);
    assert(lenDfs == 0);

    cout << "LC #199 Binary Tree Right Side View (raw array): passed\n";
    return 0;
}
