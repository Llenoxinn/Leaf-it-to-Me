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

// Approach 1: Recursive Preorder DFS — O(n) time, O(h) space
int invertTreeDFS(TreeArena &t, int u) {
    if (u == -1) return -1;
    int tmp = t.left[u];
    t.left[u] = t.right[u];
    t.right[u] = tmp;
    invertTreeDFS(t, t.left[u]);
    invertTreeDFS(t, t.right[u]);
    return u;
}

// Approach 2: Iterative BFS Queue Swap — O(n) time, O(w) space
int invertTreeBFS(TreeArena &t, int root) {
    if (root == -1) return -1;
    queue<int> q;
    q.push(root);
    while (!q.empty()) {
        int curr = q.front();
        q.pop();
        int tmp = t.left[curr];
        t.left[curr] = t.right[curr];
        t.right[curr] = tmp;
        if (t.left[curr] != -1) q.push(t.left[curr]);
        if (t.right[curr] != -1) q.push(t.right[curr]);
    }
    return root;
}

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

int buildSample(TreeArena &t, int &rRoot) {
    int n4 = t.newNode(4);
    int n2 = t.newNode(2);
    int n7 = t.newNode(7);
    int n1 = t.newNode(1);
    int n3 = t.newNode(3);
    int n6 = t.newNode(6);
    int n9 = t.newNode(9);
    t.left[n4] = n2;
    t.right[n4] = n7;
    t.left[n2] = n1;
    t.right[n2] = n3;
    t.left[n7] = n6;
    t.right[n7] = n9;
    rRoot = n4;
    return n4;
}

int main() {
    TreeArena emptyTree;
    assert(invertTreeDFS(emptyTree, -1) == -1);
    assert(invertTreeBFS(emptyTree, -1) == -1);

    TreeArena t;
    int root = -1;
    buildSample(t, root);

    root = invertTreeDFS(t, root);
    vector<int> in1;
    inOrder(t, root, in1);
    vector<int> expected = {9, 7, 6, 4, 3, 2, 1};
    assert(in1 == expected);

    // Inverting again via BFS restores original inorder
    root = invertTreeBFS(t, root);
    vector<int> in2;
    inOrder(t, root, in2);
    vector<int> original = {1, 2, 3, 4, 6, 7, 9};
    assert(in2 == original);

    // One-child asymmetric test
    TreeArena asym;
    int a1 = asym.newNode(1);
    int a2 = asym.newNode(2);
    asym.left[a1] = a2;
    invertTreeBFS(asym, a1);
    assert(asym.left[a1] == -1 && asym.right[a1] == a2);

    cout << "LC #226 Invert Binary Tree: DFS & BFS passed\n";
    return 0;
}
