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

// Approach 1: Single-Child-Aware Postorder DFS — O(n) time, O(h) stack space
int minDepthDFS(TreeArena &t, int u) {
    if (u == -1) return 0;
    if (t.left[u] == -1) return 1 + minDepthDFS(t, t.right[u]);
    if (t.right[u] == -1) return 1 + minDepthDFS(t, t.left[u]);
    int lh = minDepthDFS(t, t.left[u]);
    int rh = minDepthDFS(t, t.right[u]);
    return 1 + (lh < rh ? lh : rh);
}

// Approach 2 (Fastest Optimal): Level-Order BFS Early Exit at First Leaf — O(n) worst time
int minDepthBFS(TreeArena &t, int root) {
    if (root == -1) return 0;
    queue<int> q;
    q.push(root);
    int depth = 1;
    while (!q.empty()) {
        int levelSize = (int)q.size();
        for (int i = 0; i < levelSize; i++) {
            int curr = q.front();
            q.pop();
            if (t.left[curr] == -1 && t.right[curr] == -1) return depth;
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        depth++;
    }
    return depth;
}

int main() {
    TreeArena emptyTree;
    assert(minDepthDFS(emptyTree, -1) == 0);
    assert(minDepthBFS(emptyTree, -1) == 0);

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
    assert(minDepthDFS(t, n3) == 2);
    assert(minDepthBFS(t, n3) == 2);

    // Single-child trap: skewed chain of 5 nodes must return 5, not 1
    TreeArena chain;
    int c2 = chain.newNode(2);
    int c3 = chain.newNode(3);
    int c4 = chain.newNode(4);
    int c5 = chain.newNode(5);
    int c6 = chain.newNode(6);
    chain.right[c2] = c3;
    chain.right[c3] = c4;
    chain.right[c4] = c5;
    chain.right[c5] = c6;
    assert(minDepthDFS(chain, c2) == 5);
    assert(minDepthBFS(chain, c2) == 5);

    cout << "LC #111 Minimum Depth of Binary Tree: DFS & BFS passed\n";
    return 0;
}
