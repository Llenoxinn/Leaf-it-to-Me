#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct TreeArena {
    vector<int> val;
    vector<int> left;
    vector<int> right;

    int newNode(int v) {
        int idx = (int)val.size();
        val.push_back(v);
        left.push_back(-1);
        right.push_back(-1);
        return idx;
    }
};

// Approach 1: Recursive Lockstep DFS — O(min(n, m)) time, O(min(h1, h2)) stack
bool isSameTreeDFS(TreeArena &a, int p, TreeArena &b, int q) {
    if (p == -1 && q == -1) return true;
    if (p == -1 || q == -1) return false;
    if (a.val[p] != b.val[q]) return false;
    return isSameTreeDFS(a, a.left[p], b, b.left[q]) &&
           isSameTreeDFS(a, a.right[p], b, b.right[q]);
}

struct NodePair {
    int p;
    int q;
};

// Approach 2: Iterative Paired-Queue BFS — O(min(n, m)) time, O(min(w1, w2)) space
bool isSameTreeBFS(TreeArena &a, int pRoot, TreeArena &b, int qRoot) {
    queue<NodePair> que;
    que.push({pRoot, qRoot});
    while (!que.empty()) {
        NodePair cur = que.front();
        que.pop();
        if (cur.p == -1 && cur.q == -1) continue;
        if (cur.p == -1 || cur.q == -1) return false;
        if (a.val[cur.p] != b.val[cur.q]) return false;
        que.push({a.left[cur.p], b.left[cur.q]});
        que.push({a.right[cur.p], b.right[cur.q]});
    }
    return true;
}

int main() {
    TreeArena emptyA, emptyB;
    assert(isSameTreeDFS(emptyA, -1, emptyB, -1));
    assert(isSameTreeBFS(emptyA, -1, emptyB, -1));

    TreeArena a;
    int a1 = a.newNode(1);
    int a2 = a.newNode(2);
    int a3 = a.newNode(3);
    a.left[a1] = a2;
    a.right[a1] = a3;

    TreeArena b;
    int b1 = b.newNode(1);
    int b2 = b.newNode(2);
    int b3 = b.newNode(3);
    b.left[b1] = b2;
    b.right[b1] = b3;

    TreeArena c;
    int c1 = c.newNode(1);
    int c2 = c.newNode(2);
    c.right[c1] = c2;

    TreeArena d;
    int d1 = d.newNode(1);
    int d2 = d.newNode(2);
    int d3 = d.newNode(4);
    d.left[d1] = d2;
    d.right[d1] = d3;

    assert(isSameTreeDFS(a, a1, b, b1));
    assert(isSameTreeBFS(a, a1, b, b1));
    assert(!isSameTreeDFS(a, a1, c, c1));
    assert(!isSameTreeBFS(a, a1, c, c1));
    assert(!isSameTreeDFS(a, a1, d, d1));
    assert(!isSameTreeBFS(a, a1, d, d1));
    assert(!isSameTreeDFS(a, a1, emptyB, -1));
    assert(!isSameTreeBFS(a, a1, emptyB, -1));

    cout << "LC #100 Same Tree: DFS & BFS passed\n";
    return 0;
}
