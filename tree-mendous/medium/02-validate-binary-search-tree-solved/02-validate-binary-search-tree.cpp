#include <cassert>
#include <climits>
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

bool validateRange(TreeArena &t, int u, long long lo, long long hi) {
    if (u == -1) return true;
    if (t.val[u] <= lo || t.val[u] >= hi) return false;
    return validateRange(t, t.left[u], lo, t.val[u]) &&
           validateRange(t, t.right[u], t.val[u], hi);
}

// Approach 1: Top-Down (lo, hi) Bounded DFS — O(n) time, O(h) stack space
bool isValidBSTBounded(TreeArena &t, int root) {
    return validateRange(t, root, LLONG_MIN, LLONG_MAX);
}

// Approach 2 (Fastest O(1)-Space): Morris Inorder Check — O(n) time, O(1) aux space
// Completes traversal so every temporary thread is cleanly unwound before returning.
bool isValidBSTMorris(TreeArena &t, int root) {
    int curr = root;
    bool hasPrev = false;
    long long prevVal = LLONG_MIN;
    bool valid = true;

    while (curr != -1) {
        if (t.left[curr] == -1) {
            if (hasPrev && t.val[curr] <= prevVal) valid = false;
            hasPrev = true;
            prevVal = t.val[curr];
            curr = t.right[curr];
        } else {
            int pred = t.left[curr];
            while (t.right[pred] != -1 && t.right[pred] != curr) {
                pred = t.right[pred];
            }
            if (t.right[pred] == -1) {
                t.right[pred] = curr;
                curr = t.left[curr];
            } else {
                t.right[pred] = -1;
                if (hasPrev && t.val[curr] <= prevVal) valid = false;
                hasPrev = true;
                prevVal = t.val[curr];
                curr = t.right[curr];
            }
        }
    }
    return valid;
}

int main() {
    TreeArena emptyTree;
    assert(isValidBSTBounded(emptyTree, -1));
    assert(isValidBSTMorris(emptyTree, -1));

    TreeArena valid;
    int v5 = valid.newNode(5);
    int v1 = valid.newNode(1);
    int v7 = valid.newNode(7);
    int v6 = valid.newNode(6);
    int v8 = valid.newNode(8);
    valid.left[v5] = v1;
    valid.right[v5] = v7;
    valid.left[v7] = v6;
    valid.right[v7] = v8;
    assert(isValidBSTBounded(valid, v5));
    assert(isValidBSTMorris(valid, v5));

    // Classic trap: 4 is in right subtree of 5
    TreeArena trap;
    int t5 = trap.newNode(5);
    int t1 = trap.newNode(1);
    int t6 = trap.newNode(6);
    int t4 = trap.newNode(4);
    int t7 = trap.newNode(7);
    trap.left[t5] = t1;
    trap.right[t5] = t6;
    trap.left[t6] = t4;
    trap.right[t6] = t7;
    assert(!isValidBSTBounded(trap, t5));
    assert(!isValidBSTMorris(trap, t5));
    // Verify Morris unwound threads cleanly
    assert(trap.right[t4] == -1);
    assert(trap.right[t1] == -1);

    // Duplicate value trap
    TreeArena dup;
    int d2a = dup.newNode(2);
    int d2b = dup.newNode(2);
    dup.left[d2a] = d2b;
    assert(!isValidBSTBounded(dup, d2a));
    assert(!isValidBSTMorris(dup, d2a));

    // INT_MIN / INT_MAX extreme bounds
    TreeArena ext;
    int eMax = ext.newNode(INT_MAX);
    int eMin = ext.newNode(INT_MIN);
    ext.left[eMax] = eMin;
    assert(isValidBSTBounded(ext, eMax));
    assert(isValidBSTMorris(ext, eMax));

    cout << "LC #98 Validate Binary Search Tree: Bounded & Morris passed\n";
    return 0;
}
