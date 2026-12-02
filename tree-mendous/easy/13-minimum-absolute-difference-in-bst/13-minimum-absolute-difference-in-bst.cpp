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

void inorderDiffHelper(TreeArena &t, int u, int &prevIdx, int &best) {
    if (u == -1) return;
    inorderDiffHelper(t, t.left[u], prevIdx, best);
    if (prevIdx != -1) {
        int diff = t.val[u] - t.val[prevIdx];
        if (diff < best) best = diff;
    }
    prevIdx = u;
    inorderDiffHelper(t, t.right[u], prevIdx, best);
}

// Approach 1: Recursive Inorder prev Tracking — O(n) time, O(h) stack space
int minDiffDFS(TreeArena &t, int root) {
    int prevIdx = -1;
    int best = INT_MAX;
    inorderDiffHelper(t, root, prevIdx, best);
    return best;
}

// Approach 2 (Fastest O(1)-Space): Morris Inorder Traversal — O(n) time, O(1) aux space
int minDiffMorris(TreeArena &t, int root) {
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
    TreeArena t1;
    int n4 = t1.newNode(4);
    int n2 = t1.newNode(2);
    int n6 = t1.newNode(6);
    t1.left[n4] = n2;
    t1.right[n4] = n6;
    t1.left[n2] = t1.newNode(1);
    t1.right[n2] = t1.newNode(3);
    assert(minDiffDFS(t1, n4) == 1);
    assert(minDiffMorris(t1, n4) == 1);

    // Closest pair is ancestor <-> grandchild (236 - 227 = 9)
    TreeArena t2;
    int m236 = t2.newNode(236);
    int m104 = t2.newNode(104);
    int m701 = t2.newNode(701);
    int m227 = t2.newNode(227);
    int m911 = t2.newNode(911);
    t2.left[m236] = m104;
    t2.right[m236] = m701;
    t2.right[m104] = m227;
    t2.right[m701] = m911;
    assert(minDiffDFS(t2, m236) == 9);
    assert(minDiffMorris(t2, m236) == 9);
    assert(t2.right[m227] == -1);

    cout << "LC #530 Min Absolute Difference in BST: DFS & Morris passed\n";
    return 0;
}
