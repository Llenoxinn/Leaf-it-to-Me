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

// Approach 1: Bottom-Up Postorder DFS — O(n) time, O(h) stack space
int maxDepthDFS(TreeArena &t, int u) {
    if (u == -1) return 0;
    int lh = maxDepthDFS(t, t.left[u]);
    int rh = maxDepthDFS(t, t.right[u]);
    return 1 + (lh > rh ? lh : rh);
}

// Approach 2: Iterative Level-Order BFS — O(n) time, O(w) queue space (stack-safe on skewed trees)
int maxDepthBFS(TreeArena &t, int root) {
    if (root == -1) return 0;
    queue<int> q;
    q.push(root);
    int levels = 0;
    while (!q.empty()) {
        int levelSize = (int)q.size();
        for (int i = 0; i < levelSize; i++) {
            int curr = q.front();
            q.pop();
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
        levels++;
    }
    return levels;
}

int main() {
    TreeArena emptyTree;
    assert(maxDepthDFS(emptyTree, -1) == 0);
    assert(maxDepthBFS(emptyTree, -1) == 0);

    TreeArena single;
    int sRoot = single.newNode(42);
    assert(maxDepthDFS(single, sRoot) == 1);
    assert(maxDepthBFS(single, sRoot) == 1);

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
    assert(maxDepthDFS(t, n3) == 3);
    assert(maxDepthBFS(t, n3) == 3);

    // Skewed tree: 1 -> 2 -> 3 -> 4
    TreeArena skewed;
    int k1 = skewed.newNode(1);
    int k2 = skewed.newNode(2);
    int k3 = skewed.newNode(3);
    int k4 = skewed.newNode(4);
    skewed.right[k1] = k2;
    skewed.right[k2] = k3;
    skewed.right[k3] = k4;
    assert(maxDepthDFS(skewed, k1) == 4);
    assert(maxDepthBFS(skewed, k1) == 4);

    cout << "LC #104 Maximum Depth: DFS=" << maxDepthDFS(t, n3)
         << ", BFS=" << maxDepthBFS(t, n3) << " (passed)\n";
    return 0;
}
