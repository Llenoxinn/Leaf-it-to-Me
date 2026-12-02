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

void inorderDiffHelper(RawTree &t, int u, int &prevIdx, int &best) {
    if (u == -1) return;
    inorderDiffHelper(t, t.left[u], prevIdx, best);
    if (prevIdx != -1) {
        int diff = t.val[u] - t.val[prevIdx];
        if (diff < best) best = diff;
    }
    prevIdx = u;
    inorderDiffHelper(t, t.right[u], prevIdx, best);
}

int minDiffDFS(RawTree &t, int root) {
    int prevIdx = -1;
    int best = INT_MAX;
    inorderDiffHelper(t, root, prevIdx, best);
    return best;
}

int minDiffMorris(RawTree &t, int root) {
    int curr = root;
    int prevIdx = -1;
    int best = INT_MAX;

    while (curr != -1) {
        if (t.left[curr] == -1) {
            if (prevIdx != -1) {
                int diff = t.val[curr] - t.val[prevIdx];
                if (diff < best) best = diff;
            }
            prevIdx = curr;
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
                if (prevIdx != -1) {
                    int diff = t.val[curr] - t.val[prevIdx];
                    if (diff < best) best = diff;
                }
                prevIdx = curr;
                curr = t.right[curr];
            }
        }
    }
    return best;
}

int main() {
    RawTree t;
    t.init();
    int m236 = t.newNode(236);
    int m104 = t.newNode(104);
    int m701 = t.newNode(701);
    int m227 = t.newNode(227);
    t.left[m236] = m104;
    t.right[m236] = m701;
    t.right[m104] = m227;
    t.right[m701] = t.newNode(911);

    assert(minDiffDFS(t, m236) == 9);
    assert(minDiffMorris(t, m236) == 9);
    assert(t.right[m227] == -1);

    cout << "LC #530 Min Absolute Difference in BST (raw array): passed\n";
    return 0;
}
