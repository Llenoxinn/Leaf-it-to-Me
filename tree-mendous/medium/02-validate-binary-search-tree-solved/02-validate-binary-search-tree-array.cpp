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

bool validateRange(RawTree &t, int u, long long lo, long long hi) {
    if (u == -1) return true;
    if (t.val[u] <= lo || t.val[u] >= hi) return false;
    return validateRange(t, t.left[u], lo, t.val[u]) &&
           validateRange(t, t.right[u], t.val[u], hi);
}

bool isValidBSTBounded(RawTree &t, int root) {
    return validateRange(t, root, LLONG_MIN, LLONG_MAX);
}

bool isValidBSTMorris(RawTree &t, int root) {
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
    RawTree valid;
    valid.init();
    int v5 = valid.newNode(5);
    int v1 = valid.newNode(1);
    int v7 = valid.newNode(7);
    valid.left[v5] = v1;
    valid.right[v5] = v7;
    valid.left[v7] = valid.newNode(6);
    valid.right[v7] = valid.newNode(8);
    assert(isValidBSTBounded(valid, v5));
    assert(isValidBSTMorris(valid, v5));

    RawTree trap;
    trap.init();
    int t5 = trap.newNode(5);
    int t1 = trap.newNode(1);
    int t6 = trap.newNode(6);
    int t4 = trap.newNode(4);
    trap.left[t5] = t1;
    trap.right[t5] = t6;
    trap.left[t6] = t4;
    trap.right[t6] = trap.newNode(7);
    assert(!isValidBSTBounded(trap, t5));
    assert(!isValidBSTMorris(trap, t5));
    assert(trap.right[t4] == -1);

    RawTree ext;
    ext.init();
    int eMax = ext.newNode(INT_MAX);
    ext.left[eMax] = ext.newNode(INT_MIN);
    assert(isValidBSTBounded(ext, eMax));
    assert(isValidBSTMorris(ext, eMax));

    cout << "LC #98 Validate Binary Search Tree (raw array): passed\n";
    return 0;
}
