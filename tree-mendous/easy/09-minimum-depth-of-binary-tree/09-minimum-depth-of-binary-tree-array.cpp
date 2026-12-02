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

int minDepthDFS(RawTree &t, int u) {
    if (u == -1) return 0;
    if (t.left[u] == -1) return 1 + minDepthDFS(t, t.right[u]);
    if (t.right[u] == -1) return 1 + minDepthDFS(t, t.left[u]);
    int lh = minDepthDFS(t, t.left[u]);
    int rh = minDepthDFS(t, t.right[u]);
    return 1 + (lh < rh ? lh : rh);
}

int minDepthBFS(RawTree &t, int root) {
    if (root == -1) return 0;
    RawQueue q;
    q.init();
    q.push(root);
    int depth = 1;
    while (!q.empty()) {
        int levelSize = q.size();
        for (int i = 0; i < levelSize; i++) {
            int curr = q.pop();
            if (t.left[curr] == -1 && t.right[curr] == -1) return depth;
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        depth++;
    }
    return depth;
}

int main() {
    RawTree t;
    t.init();
    int n3 = t.newNode(3);
    int n9 = t.newNode(9);
    int n20 = t.newNode(20);
    t.left[n3] = n9;
    t.right[n3] = n20;
    t.left[n20] = t.newNode(15);
    t.right[n20] = t.newNode(7);
    assert(minDepthDFS(t, n3) == 2);
    assert(minDepthBFS(t, n3) == 2);

    RawTree chain;
    chain.init();
    int c2 = chain.newNode(2);
    int cur = c2;
    for (int k = 3; k <= 6; k++) {
        int nxt = chain.newNode(k);
        chain.right[cur] = nxt;
        cur = nxt;
    }
    assert(minDepthDFS(chain, c2) == 5);
    assert(minDepthBFS(chain, c2) == 5);
    assert(minDepthDFS(chain, -1) == 0);
    assert(minDepthBFS(chain, -1) == 0);

    cout << "LC #111 Minimum Depth of Binary Tree (raw array): passed\n";
    return 0;
}
