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

// Approach 1: BFS + Post-Level Manual Reversal — O(n) time, O(w) queue space
vector<vector<int>> zigzagReverseBFS(TreeArena &t, int root) {
    vector<vector<int>> res;
    if (root == -1) return res;
    queue<int> q;
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int levelSize = (int)q.size();
        vector<int> layer;
        for (int i = 0; i < levelSize; i++) {
            int curr = q.front();
            q.pop();
            layer.push_back(t.val[curr]);
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        if (!leftToRight) {
            int l = 0, r = levelSize - 1;
            while (l < r) {
                int tmp = layer[l];
                layer[l] = layer[r];
                layer[r] = tmp;
                l++;
                r--;
            }
        }
        res.push_back(layer);
        leftToRight = !leftToRight;
    }
    return res;
}

// Approach 2 (Fastest Optimal): BFS with Direct Index Placement — single-pass per layer
vector<vector<int>> zigzagDirectBFS(TreeArena &t, int root) {
    vector<vector<int>> res;
    if (root == -1) return res;
    queue<int> q;
    q.push(root);
    bool leftToRight = true;

    while (!q.empty()) {
        int levelSize = (int)q.size();
        vector<int> layer(levelSize, 0);
        for (int i = 0; i < levelSize; i++) {
            int curr = q.front();
            q.pop();
            int pos = leftToRight ? i : (levelSize - 1 - i);
            layer[pos] = t.val[curr];
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        res.push_back(layer);
        leftToRight = !leftToRight;
    }
    return res;
}

int main() {
    TreeArena emptyTree;
    assert(zigzagReverseBFS(emptyTree, -1).empty());
    assert(zigzagDirectBFS(emptyTree, -1).empty());

    TreeArena t;
    int n3 = t.newNode(3);
    int n9 = t.newNode(9);
    int n20 = t.newNode(20);
    int n15 = t.newNode(15);
    int n7 = t.newNode(7);
    t.left[n3] = n9;
    t.right[n3] = n20;
    t.left[n20] = n15;
    t.right[n20] = n7;

    vector<vector<int>> expected = {{3}, {20, 9}, {15, 7}};
    assert(zigzagReverseBFS(t, n3) == expected);
    assert(zigzagDirectBFS(t, n3) == expected);

    // 4-level complete-ish tree to verify odd-even alternation past depth 2
    TreeArena t2;
    int a1 = t2.newNode(1), a2 = t2.newNode(2), a3 = t2.newNode(3);
    int a4 = t2.newNode(4), a5 = t2.newNode(5);
    t2.left[a1] = a2; t2.right[a1] = a3;
    t2.left[a2] = a4; t2.right[a3] = a5;
    vector<vector<int>> exp2 = {{1}, {3, 2}, {4, 5}};
    assert(zigzagReverseBFS(t2, a1) == exp2);
    assert(zigzagDirectBFS(t2, a1) == exp2);

    cout << "LC #103 Zigzag Level Order Traversal: Reverse & Direct passed\n";
    return 0;
}
