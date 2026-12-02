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

void revPostDFS(TreeArena &t, int u, int &prev) {
    if (u == -1) return;
    revPostDFS(t, t.right[u], prev);
    revPostDFS(t, t.left[u], prev);
    t.right[u] = prev;
    t.left[u] = -1;
    prev = u;
}

// Approach 1: Reverse Postorder (Right -> Left -> Root) — O(n) time, O(h) stack space
void flattenReversePostorder(TreeArena &t, int root) {
    int prev = -1;
    revPostDFS(t, root, prev);
}

// Approach 2 (Fastest O(1)-Space): Morris-Style In-Place Rewiring — O(n) time, O(1) space
void flattenMorrisO1(TreeArena &t, int root) {
    int curr = root;
    while (curr != -1) {
        if (t.left[curr] != -1) {
            int pred = t.left[curr];
            while (t.right[pred] != -1) pred = t.right[pred];
            t.right[pred] = t.right[curr];
            t.right[curr] = t.left[curr];
            t.left[curr] = -1;
        }
        curr = t.right[curr];
    }
}

int buildSample(TreeArena &t) {
    int n1 = t.newNode(1);
    int n2 = t.newNode(2);
    int n5 = t.newNode(5);
    int n3 = t.newNode(3);
    int n4 = t.newNode(4);
    int n6 = t.newNode(6);
    t.left[n1] = n2;
    t.right[n1] = n5;
    t.left[n2] = n3;
    t.right[n2] = n4;
    t.right[n5] = n6;
    return n1;
}

vector<int> extractRightChain(TreeArena &t, int root) {
    vector<int> chain;
    int curr = root;
    while (curr != -1) {
        assert(t.left[curr] == -1);
        chain.push_back(t.val[curr]);
        curr = t.right[curr];
    }
    return chain;
}

int main() {
    vector<int> expected = {1, 2, 3, 4, 5, 6};

    TreeArena t1;
    int r1 = buildSample(t1);
    flattenReversePostorder(t1, r1);
    assert(extractRightChain(t1, r1) == expected);

    TreeArena t2;
    int r2 = buildSample(t2);
    flattenMorrisO1(t2, r2);
    assert(extractRightChain(t2, r2) == expected);

    TreeArena emptyTree;
    flattenMorrisO1(emptyTree, -1);

    cout << "LC #114 Flatten Binary Tree to Linked List: RevPostorder & Morris passed\n";
    return 0;
}
