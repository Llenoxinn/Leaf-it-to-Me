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

int maxDepthDFS(RawTree &t, int u) {
    if (u == -1) return 0;
    int lh = maxDepthDFS(t, t.left[u]);
    int rh = maxDepthDFS(t, t.right[u]);
    return 1 + (lh > rh ? lh : rh);
}

int maxDepthBFS(RawTree &t, int root) {
    if (root == -1) return 0;
    RawQueue q;
    q.init();
    q.push(root);
    int levels = 0;
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            int curr = q.pop();
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        levels++;
    }
    return levels;
}

int main() {
    RawTree emptyTree;
    emptyTree.init();
    assert(maxDepthDFS(emptyTree, -1) == 0);
    assert(maxDepthBFS(emptyTree, -1) == 0);

    RawTree t;
    t.init();
    int n3 = t.newNode(3);
    int n9 = t.newNode(9);
    int n20 = t.newNode(20);
    int n15 = t.newNode(15);
    int n7 = t.newNode(7);
    t.left[n3] = n9;
    t.right[n3] = n20;
    t.left[n20] = n15;
    t.right[n20] = n7;
    assert(maxDepthDFS(t, n3) == 3);
    assert(maxDepthBFS(t, n3) == 3);

    RawTree skewed;
    skewed.init();
    int prev = -1;
    int root = -1;
    for (int i = 0; i < 6; i++) {
        int idx = skewed.newNode(i);
        if (root == -1) root = idx;
        else skewed.left[prev] = idx;
        prev = idx;
    }
    assert(maxDepthDFS(skewed, root) == 6);
    assert(maxDepthBFS(skewed, root) == 6);

    cout << "LC #104 Maximum Depth (raw array): passed\n";
    return 0;
}
