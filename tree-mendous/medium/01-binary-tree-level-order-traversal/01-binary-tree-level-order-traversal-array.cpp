#include <cassert>
#include <iostream>

using namespace std;

#define MAX_NODES 512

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

struct LevelResult {
    int levelCount;
    int levelLen[MAX_NODES];
    int levelVals[MAX_NODES][64];

    void init() {
        levelCount = 0;
        for (int i = 0; i < MAX_NODES; i++) levelLen[i] = 0;
    }
};

void levelOrderBFS(RawTree &t, int root, LevelResult &res) {
    res.init();
    if (root == -1) return;
    RawQueue q;
    q.init();
    q.push(root);
    while (!q.empty()) {
        int levelSize = q.size();
        int lv = res.levelCount++;
        for (int i = 0; i < levelSize; i++) {
            int curr = q.pop();
            res.levelVals[lv][res.levelLen[lv]++] = t.val[curr];
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
    }
}

void dfsLevel(RawTree &t, int u, int depth, LevelResult &res) {
    if (u == -1) return;
    if (depth >= res.levelCount) res.levelCount = depth + 1;
    res.levelVals[depth][res.levelLen[depth]++] = t.val[u];
    dfsLevel(t, t.left[u], depth + 1, res);
    dfsLevel(t, t.right[u], depth + 1, res);
}

void levelOrderDFS(RawTree &t, int root, LevelResult &res) {
    res.init();
    dfsLevel(t, root, 0, res);
}

int main() {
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

    LevelResult rBfs, rDfs;
    levelOrderBFS(t, n3, rBfs);
    levelOrderDFS(t, n3, rDfs);

    assert(rBfs.levelCount == 3 && rDfs.levelCount == 3);
    assert(rBfs.levelLen[0] == 1 && rBfs.levelVals[0][0] == 3);
    assert(rBfs.levelLen[1] == 2 && rBfs.levelVals[1][0] == 9 && rBfs.levelVals[1][1] == 20);
    assert(rBfs.levelLen[2] == 2 && rBfs.levelVals[2][0] == 15 && rBfs.levelVals[2][1] == 7);
    for (int lv = 0; lv < 3; lv++) {
        assert(rDfs.levelLen[lv] == rBfs.levelLen[lv]);
        for (int j = 0; j < rBfs.levelLen[lv]; j++) {
            assert(rDfs.levelVals[lv][j] == rBfs.levelVals[lv][j]);
        }
    }

    levelOrderBFS(t, -1, rBfs);
    assert(rBfs.levelCount == 0);

    cout << "LC #102 Binary Tree Level Order Traversal (raw array): passed\n";
    return 0;
}
