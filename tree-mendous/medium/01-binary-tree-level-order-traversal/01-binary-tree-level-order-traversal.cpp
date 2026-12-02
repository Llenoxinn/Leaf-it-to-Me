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

// Approach 1: Iterative Queue BFS with levelSize snapshot — O(n) time, O(w) aux space
vector<vector<int>> levelOrderBFS(TreeArena &t, int root) {
    vector<vector<int>> levels;
    if (root == -1) return levels;

    queue<int> q;
    q.push(root);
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
        levels.push_back(layer);
    }
    return levels;
}

void dfsLevel(TreeArena &t, int u, int depth, vector<vector<int>> &levels) {
    if (u == -1) return;
    if (depth == (int)levels.size()) levels.push_back(vector<int>());
    levels[depth].push_back(t.val[u]);
    dfsLevel(t, t.left[u], depth + 1, levels);
    dfsLevel(t, t.right[u], depth + 1, levels);
}

// Approach 2: Depth-Indexed Preorder DFS — O(n) time, O(h) aux stack space
vector<vector<int>> levelOrderDFS(TreeArena &t, int root) {
    vector<vector<int>> levels;
    dfsLevel(t, root, 0, levels);
    return levels;
}

int main() {
    TreeArena emptyTree;
    assert(levelOrderBFS(emptyTree, -1).empty());
    assert(levelOrderDFS(emptyTree, -1).empty());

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

    vector<vector<int>> expected = {{3}, {9, 20}, {15, 7}};
    assert(levelOrderBFS(t, n3) == expected);
    assert(levelOrderDFS(t, n3) == expected);

    TreeArena single;
    int s = single.newNode(1);
    vector<vector<int>> expectedSingle = {{1}};
    assert(levelOrderBFS(single, s) == expectedSingle);
    assert(levelOrderDFS(single, s) == expectedSingle);

    cout << "LC #102 Binary Tree Level Order Traversal: BFS & DFS passed\n";
    return 0;
}
