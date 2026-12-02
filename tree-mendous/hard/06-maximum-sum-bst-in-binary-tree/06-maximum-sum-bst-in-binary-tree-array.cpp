#include <cassert>
#include <climits>
#include <iostream>

using namespace std;

#define MAX_NODES 1024

struct RawTree {
    int val[MAX_NODES];
    int left[MAX_NODES];
    int right[MAX_NODES];
    int count;

    void init() { count = 0; }

    int newNode(int v) {
        int idx = count++;
        val[idx] = v;
        left[idx] = -1;
        right[idx] = -1;
        return idx;
    }
};

struct SubtreeInfo {
    bool isBST;
    long long minVal;
    long long maxVal;
    int sum;
};

SubtreeInfo dfsBST(RawTree &t, int u, int &bestSum) {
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

int maxSumBSTBottomUp(RawTree &t, int root) {
    int bestSum = 0;
    dfsBST(t, root, bestSum);
    return bestSum;
}

bool checkBSTTop(RawTree &t, int u, long long lo, long long hi, int &sumOut) {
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

void sweepTopDown(RawTree &t, int u, int &bestSum) {
    if (u == -1) return;
    int s = 0;
    if (checkBSTTop(t, u, LLONG_MIN, LLONG_MAX, s)) {
        if (s > bestSum) bestSum = s;
    }
    sweepTopDown(t, t.left[u], bestSum);
    sweepTopDown(t, t.right[u], bestSum);
}

int maxSumBSTTopDown(RawTree &t, int root) {
    int bestSum = 0;
    sweepTopDown(t, root, bestSum);
    return bestSum;
}

int main() {
    RawTree t;
    t.init();
    int n1 = t.newNode(1);
    int n4 = t.newNode(4);
    int n3 = t.newNode(3);
    int n5 = t.newNode(5);
    t.left[n1] = n4; t.right[n1] = n3;
    t.left[n4] = t.newNode(2); t.right[n4] = t.newNode(4);
    t.left[n3] = t.newNode(2); t.right[n3] = n5;
    t.left[n5] = t.newNode(4); t.right[n5] = t.newNode(6);

    assert(maxSumBSTTopDown(t, n1) == 20);
    assert(maxSumBSTBottomUp(t, n1) == 20);

    RawTree neg;
    neg.init();
    int g4 = neg.newNode(-4);
    neg.left[g4] = neg.newNode(-2);
    neg.right[g4] = neg.newNode(-5);
    assert(maxSumBSTTopDown(neg, g4) == 0);
    assert(maxSumBSTBottomUp(neg, g4) == 0);

    cout << "LC #1373 Maximum Sum BST in Binary Tree (raw array): passed\n";
    return 0;
}
