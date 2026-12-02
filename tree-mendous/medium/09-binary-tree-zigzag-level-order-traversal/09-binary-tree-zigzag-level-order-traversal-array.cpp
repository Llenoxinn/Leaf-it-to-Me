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

void zigzagReverseBFS(RawTree &t, int root, LevelResult &res) {
    res.init();
    if (root == -1) return;
    RawQueue q;
    q.init();
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int levelSize = q.size();
        int lv = res.levelCount++;
        res.levelLen[lv] = levelSize;
        for (int i = 0; i < levelSize; i++) {
            int curr = q.pop();
            res.levelVals[lv][i] = t.val[curr];
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        if (!leftToRight) {
            int l = 0, r = levelSize - 1;
            while (l < r) {
                int tmp = res.levelVals[lv][l];
                res.levelVals[lv][l] = res.levelVals[lv][r];
                res.levelVals[lv][r] = tmp;
                l++;
                r--;
            }
        }
        leftToRight = !leftToRight;
    }
}

void zigzagDirectBFS(RawTree &t, int root, LevelResult &res) {
    res.init();
    if (root == -1) return;
    RawQueue q;
    q.init();
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int levelSize = q.size();
        int lv = res.levelCount++;
        res.levelLen[lv] = levelSize;
        for (int i = 0; i < levelSize; i++) {
            int curr = q.pop();
            int pos = leftToRight ? i : (levelSize - 1 - i);
            res.levelVals[lv][pos] = t.val[curr];
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        leftToRight = !leftToRight;
    }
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

    LevelResult r1, r2;
    zigzagReverseBFS(t, n3, r1);
    zigzagDirectBFS(t, n3, r2);

    assert(r1.levelCount == 3 && r2.levelCount == 3);
    assert(r1.levelVals[0][0] == 3);
    assert(r1.levelVals[1][0] == 20 && r1.levelVals[1][1] == 9);
    assert(r1.levelVals[2][0] == 15 && r1.levelVals[2][1] == 7);
    for (int lv = 0; lv < 3; lv++) {
        assert(r2.levelLen[lv] == r1.levelLen[lv]);
        for (int j = 0; j < r1.levelLen[lv]; j++) {
            assert(r2.levelVals[lv][j] == r1.levelVals[lv][j]);
        }
    }

    cout << "LC #103 Zigzag Level Order Traversal (raw array): passed\n";
    return 0;
}
