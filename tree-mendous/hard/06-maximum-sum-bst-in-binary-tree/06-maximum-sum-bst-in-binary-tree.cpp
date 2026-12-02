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

bool checkBSTTop(TreeArena &t, int u, long long lo, long long hi, int &sumOut) {
    if (u == -1) {
        sumOut = 0;
        return true;
    }
    if (t.val[u] <= lo || t.val[u] >= hi) return false;
    int lSum = 0, rSum = 0;
    if (!checkBSTTop(t, t.left[u], lo, t.val[u], lSum)) return false;
    if (!checkBSTTop(t, t.right[u], t.val[u], hi, rSum)) return false;
    sumOut = t.val[u] + lSum + rSum;
    return true;
}

void sweepTopDown(TreeArena &t, int u, int &bestSum) {
    if (u == -1) return;
    int s = 0;
    if (checkBSTTop(t, u, LLONG_MIN, LLONG_MAX, s)) {
        if (s > bestSum) bestSum = s;
    }
    sweepTopDown(t, t.left[u], bestSum);
    sweepTopDown(t, t.right[u], bestSum);
}

// Approach 1: Top-Down Validate + Sum Per Subtree — O(n^2) worst case
int maxSumBSTTopDown(TreeArena &t, int root) {
    int bestSum = 0;
    sweepTopDown(t, root, bestSum);
    return bestSum;
}

struct SubtreeInfo {
    bool isBST;
    long long minVal;
    long long maxVal;
    int sum;
};

SubtreeInfo dfsBST(TreeArena &t, int u, int &bestSum) {
    if (u == -1) return {true, LLONG_MAX, LLONG_MIN, 0};

    SubtreeInfo L = dfsBST(t, t.left[u], bestSum);
    SubtreeInfo R = dfsBST(t, t.right[u], bestSum);

    if (L.isBST && R.isBST && L.maxVal < t.val[u] && t.val[u] < R.minVal) {
        int total = t.val[u] + L.sum + R.sum;
        if (total > bestSum) bestSum = total;
        long long mn = t.val[u] < L.minVal ? t.val[u] : L.minVal;
        long long mx = t.val[u] > R.maxVal ? t.val[u] : R.maxVal;
        return {true, mn, mx, total};
    }
    return {false, 0, 0, 0};
}

// Approach 2 (Fastest Optimal): Bottom-Up 4-Tuple Postorder DP — O(n) time, O(h) space
int maxSumBSTBottomUp(TreeArena &t, int root) {
    int bestSum = 0;
    dfsBST(t, root, bestSum);
    return bestSum;
}

int main() {
    TreeArena t;
    int n1 = t.newNode(1);
    int n4 = t.newNode(4);
    int n2a = t.newNode(2);
    int n4b = t.newNode(4);
    int n3 = t.newNode(3);
    int n2b = t.newNode(2);
    int n5 = t.newNode(5);
    int n4c = t.newNode(4);
    int n6 = t.newNode(6);

    t.left[n1] = n4; t.right[n1] = n3;
    t.left[n4] = n2a; t.right[n4] = n4b;
    t.left[n3] = n2b; t.right[n3] = n5;
    t.left[n5] = n4c; t.right[n5] = n6;

    assert(maxSumBSTTopDown(t, n1) == 20);
    assert(maxSumBSTBottomUp(t, n1) == 20);

    // All-negative tree -> empty BST sum is 0
    TreeArena neg;
    int g4 = neg.newNode(-4);
    neg.left[g4] = neg.newNode(-2);
    neg.right[g4] = neg.newNode(-5);
    assert(maxSumBSTTopDown(neg, g4) == 0);
    assert(maxSumBSTBottomUp(neg, g4) == 0);

    cout << "LC #1373 Maximum Sum BST in Binary Tree: TopDown & BottomUp passed\n";
    return 0;
}
