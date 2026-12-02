#include <cassert>
#include <iostream>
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

// Approach 1: Recursive BST Insert — O(h) time, O(h) call stack
int insertBSTRecursive(TreeArena &t, int u, int val) {
    if (u == -1) return t.newNode(val);
    if (val < t.val[u]) t.left[u] = insertBSTRecursive(t, t.left[u], val);
    else if (val > t.val[u]) t.right[u] = insertBSTRecursive(t, t.right[u], val);
    return u;
}

// Approach 2 (Fastest Optimal): Iterative BST Insert — O(h) time, O(1) aux space
int insertBSTIterative(TreeArena &t, int root, int val) {
    if (root == -1) return t.newNode(val);
    int curr = root;
    int prev = -1;
    while (curr != -1) {
        prev = curr;
        if (val == t.val[curr]) return root;
        curr = (val < t.val[curr]) ? t.left[curr] : t.right[curr];
    }
    int n = t.newNode(val);
    if (val < t.val[prev]) t.left[prev] = n;
    else t.right[prev] = n;
    return root;
}

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

int main() {
    TreeArena tRec;
    int rRec = -1;
    int vals[6] = {4, 2, 7, 1, 3, 5};
    for (int i = 0; i < 6; i++) rRec = insertBSTRecursive(tRec, rRec, vals[i]);

    TreeArena tIter;
    int rIter = -1;
    for (int i = 0; i < 6; i++) rIter = insertBSTIterative(tIter, rIter, vals[i]);

    vector<int> expected = {1, 2, 3, 4, 5, 7};
    vector<int> outRec, outIter;
    inOrder(tRec, rRec, outRec);
    inOrder(tIter, rIter, outIter);
    assert(outRec == expected);
    assert(outIter == expected);
    assert(tIter.left[tIter.right[rIter]] != -1 &&
           tIter.val[tIter.left[tIter.right[rIter]]] == 5);

    cout << "LC #701 Insert into a BST: Recursive & Iterative passed\n";
    return 0;
}
