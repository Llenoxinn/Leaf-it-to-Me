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

struct NodePair {
    int p;
    int q;
};

struct RawPairQueue {
    NodePair data[MAX_NODES * 2];
    int head;
    int tail;
    int sz;

    void init() {
        head = 0;
        tail = 0;
        sz = 0;
    }

    bool empty() { return sz == 0; }

    void push(int p, int q) {
        data[tail] = {p, q};
        tail = (tail + 1) % (MAX_NODES * 2);
        sz++;
    }

    NodePair pop() {
        NodePair x = data[head];
        head = (head + 1) % (MAX_NODES * 2);
        sz--;
        return x;
    }
};

bool isSameTreeDFS(RawTree &a, int p, RawTree &b, int q) {
    if (p == -1 && q == -1) return true;
    if (p == -1 || q == -1) return false;
    if (a.val[p] != b.val[q]) return false;
    return isSameTreeDFS(a, a.left[p], b, b.left[q]) &&
           isSameTreeDFS(a, a.right[p], b, b.right[q]);
}

bool isSameTreeBFS(RawTree &a, int pRoot, RawTree &b, int qRoot) {
    RawPairQueue que;
    que.init();
    que.push(pRoot, qRoot);
    while (!que.empty()) {
        NodePair cur = que.pop();
        if (cur.p == -1 && cur.q == -1) continue;
        if (cur.p == -1 || cur.q == -1) return false;
        if (a.val[cur.p] != b.val[cur.q]) return false;
        que.push(a.left[cur.p], b.left[cur.q]);
        que.push(a.right[cur.p], b.right[cur.q]);
    }
    return true;
}

int main() {
    RawTree a, b, c;
    a.init();
    b.init();
    c.init();

    int a1 = a.newNode(1);
    a.left[a1] = a.newNode(2);
    a.right[a1] = a.newNode(3);

    int b1 = b.newNode(1);
    b.left[b1] = b.newNode(2);
    b.right[b1] = b.newNode(3);

    int c1 = c.newNode(1);
    c.right[c1] = c.newNode(2);

    assert(isSameTreeDFS(a, a1, b, b1));
    assert(isSameTreeBFS(a, a1, b, b1));
    assert(!isSameTreeDFS(a, a1, c, c1));
    assert(!isSameTreeBFS(a, a1, c, c1));
    assert(isSameTreeDFS(a, -1, b, -1));
    assert(isSameTreeBFS(a, -1, b, -1));

    cout << "LC #100 Same Tree (raw array): passed\n";
    return 0;
}
