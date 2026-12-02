#include <cassert>
#include <iostream>
#include <stack>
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

// Approach 1: Recursive Top-Down Remaining-Sum DFS — O(n) time, O(h) call stack
bool hasPathSumDFS(TreeArena &t, int u, int targetSum) {
    if (u == -1) return false;
    if (t.left[u] == -1 && t.right[u] == -1) {
        return t.val[u] == targetSum;
    }
    int rem = targetSum - t.val[u];
    return hasPathSumDFS(t, t.left[u], rem) || hasPathSumDFS(t, t.right[u], rem);
}

struct PathFrame {
    int u;
    int rem;
};

// Approach 2: Iterative (node, rem) Stack DFS — O(n) time, O(h) explicit stack
bool hasPathSumIterative(TreeArena &t, int root, int targetSum) {
    if (root == -1) return false;
    stack<PathFrame> st;
    st.push({root, targetSum});
    while (!st.empty()) {
        PathFrame f = st.top();
        st.pop();
        if (t.left[f.u] == -1 && t.right[f.u] == -1) {
            if (t.val[f.u] == f.rem) return true;
            continue;
        }
        int nextRem = f.rem - t.val[f.u];
        if (t.right[f.u] != -1) st.push({t.right[f.u], nextRem});
        if (t.left[f.u] != -1) st.push({t.left[f.u], nextRem});
    }
    return false;
}

int main() {
    TreeArena emptyTree;
    assert(!hasPathSumDFS(emptyTree, -1, 0));
    assert(!hasPathSumIterative(emptyTree, -1, 0));

    TreeArena t;
    int n5 = t.newNode(5);
    int n4l = t.newNode(4);
    int n8 = t.newNode(8);
    int n11 = t.newNode(11);
    int n7 = t.newNode(7);
    int n2 = t.newNode(2);
    int n13 = t.newNode(13);
    int n4r = t.newNode(4);
    int n1 = t.newNode(1);
    t.left[n5] = n4l;
    t.right[n5] = n8;
    t.left[n4l] = n11;
    t.left[n11] = n7;
    t.right[n11] = n2;
    t.left[n8] = n13;
    t.right[n8] = n4r;
    t.right[n4r] = n1;

    assert(hasPathSumDFS(t, n5, 22));
    assert(hasPathSumIterative(t, n5, 22));
    assert(!hasPathSumDFS(t, n5, 5));
    assert(!hasPathSumIterative(t, n5, 5));

    // Pitfall: 1 -> left(2), targetSum = 1 must be false (1 is not a leaf)
    TreeArena trap;
    int t1 = trap.newNode(1);
    trap.left[t1] = trap.newNode(2);
    assert(!hasPathSumDFS(trap, t1, 1));
    assert(!hasPathSumIterative(trap, t1, 1));

    // Negative values: -2 -> right(-3), targetSum = -5
    TreeArena neg;
    int g1 = neg.newNode(-2);
    neg.right[g1] = neg.newNode(-3);
    assert(hasPathSumDFS(neg, g1, -5));
    assert(hasPathSumIterative(neg, g1, -5));

    cout << "LC #112 Path Sum: DFS & Iterative passed\n";
    return 0;
}
