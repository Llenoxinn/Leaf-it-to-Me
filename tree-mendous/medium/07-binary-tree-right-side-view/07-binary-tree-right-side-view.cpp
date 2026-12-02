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

// Approach 1: Queue BFS Last-Node Snapshot — O(n) time, O(w) space
vector<int> rightSideViewBFS(TreeArena &t, int root) {
    vector<int> view;
    if (root == -1) return view;
    queue<int> q;
    q.push(root);
    while (!q.empty()) {
        int levelSize = (int)q.size();
        for (int i = 0; i < levelSize; i++) {
            int curr = q.front();
            q.pop();
            if (i == levelSize - 1) view.push_back(t.val[curr]);
            if (t.left[curr] != -1) q.push(t.left[curr]);
            if (t.right[curr] != -1) q.push(t.right[curr]);
        }
    }
    return view;
}

void dfsRightFirst(TreeArena &t, int u, int depth, vector<int> &view) {
    if (u == -1) return;
    if (depth == (int)view.size()) view.push_back(t.val[u]);
    dfsRightFirst(t, t.right[u], depth + 1, view);
    dfsRightFirst(t, t.left[u], depth + 1, view);
}

// Approach 2: Right-First Preorder DFS — O(n) time, O(h) aux stack space
vector<int> rightSideViewDFS(TreeArena &t, int root) {
    vector<int> view;
    dfsRightFirst(t, root, 0, view);
    return view;
}

int main() {
    TreeArena emptyTree;
    assert(rightSideViewBFS(emptyTree, -1).empty());
    assert(rightSideViewDFS(emptyTree, -1).empty());

    TreeArena t;
    int n1 = t.newNode(1);
    int n2 = t.newNode(2);
    int n3 = t.newNode(3);
    int n5 = t.newNode(5);
    int n4 = t.newNode(4);
    int n7 = t.newNode(7);
    t.left[n1] = n2;
    t.right[n1] = n3;
    t.right[n2] = n5;
    t.right[n3] = n4;
    t.left[n5] = n7; // deeper left subtree!

    vector<int> expected = {1, 3, 4, 7};
    assert(rightSideViewBFS(t, n1) == expected);
    assert(rightSideViewDFS(t, n1) == expected);

    TreeArena leftChain;
    int a1 = leftChain.newNode(10);
    int a2 = leftChain.newNode(20);
    leftChain.left[a1] = a2;
    vector<int> expLeft = {10, 20};
    assert(rightSideViewBFS(leftChain, a1) == expLeft);
    assert(rightSideViewDFS(leftChain, a1) == expLeft);

    cout << "LC #199 Binary Tree Right Side View: BFS & DFS passed\n";
    return 0;
}
