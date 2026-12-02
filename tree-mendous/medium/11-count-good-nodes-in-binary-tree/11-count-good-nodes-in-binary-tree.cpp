#include <cassert>
#include <climits>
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

int goodDFS(TreeArena &t, int u, int maxSoFar) {
    if (u == -1) return 0;
    int good = (t.val[u] >= maxSoFar) ? 1 : 0;
    int nextMax = (t.val[u] > maxSoFar) ? t.val[u] : maxSoFar;
    return good + goodDFS(t, t.left[u], nextMax) + goodDFS(t, t.right[u], nextMax);
}

// Approach 1: Recursive Top-Down Max-So-Far DFS — O(n) time, O(h) call stack
int goodNodesDFS(TreeArena &t, int root) {
    if (root == -1) return 0;
    return goodDFS(t, root, INT_MIN);
}

struct GoodFrame {
    int u;
    int maxSoFar;
};

// Approach 2: Iterative (node, maxSoFar) Stack DFS — O(n) time, O(h) explicit stack
int goodNodesIterative(TreeArena &t, int root) {
    if (root == -1) return 0;
    stack<GoodFrame> st;
    st.push({root, INT_MIN});
    int total = 0;
    while (!st.empty()) {
        GoodFrame f = st.top();
        st.pop();
        if (t.val[f.u] >= f.maxSoFar) total++;
        int nextMax = (t.val[f.u] > f.maxSoFar) ? t.val[f.u] : f.maxSoFar;
        if (t.right[f.u] != -1) st.push({t.right[f.u], nextMax});
        if (t.left[f.u] != -1) st.push({t.left[f.u], nextMax});
    }
    return total;
}

int main() {
    TreeArena emptyTree;
    assert(goodNodesDFS(emptyTree, -1) == 0);
    assert(goodNodesIterative(emptyTree, -1) == 0);

    TreeArena t;
    int n3 = t.newNode(3);
    int n1 = t.newNode(1);
    int n4 = t.newNode(4);
    int n3b = t.newNode(3);
    int n1b = t.newNode(1);
    int n5 = t.newNode(5);
    t.left[n3] = n1;
    t.right[n3] = n4;
    t.left[n1] = n3b;
    t.left[n4] = n1b;
    t.right[n4] = n5;
    assert(goodNodesDFS(t, n3) == 4);
    assert(goodNodesIterative(t, n3) == 4);

    // Negative values trap (never seed maxSoFar = 0!)
    TreeArena neg;
    int gM1 = neg.newNode(-1);
    int gM5 = neg.newNode(-5);
    int gM1b = neg.newNode(-1);
    neg.left[gM1] = gM5;
    neg.right[gM1] = gM1b;
    assert(goodNodesDFS(neg, gM1) == 2);
    assert(goodNodesIterative(neg, gM1) == 2);

    cout << "LC #1448 Count Good Nodes: DFS & Iterative passed\n";
    return 0;
}
