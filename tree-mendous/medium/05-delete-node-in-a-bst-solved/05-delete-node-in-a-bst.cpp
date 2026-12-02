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

// Approach 1: Recursive 3-Case BST Delete — O(h) time, O(h) stack space
int deleteNodeRecursive(TreeArena &t, int u, int key) {
    if (u == -1) return -1;
    if (key < t.val[u]) {
        t.left[u] = deleteNodeRecursive(t, t.left[u], key);
    } else if (key > t.val[u]) {
        t.right[u] = deleteNodeRecursive(t, t.right[u], key);
    } else {
        if (t.left[u] == -1) return t.right[u];
        if (t.right[u] == -1) return t.left[u];
        int succ = t.right[u];
        while (t.left[succ] != -1) succ = t.left[succ];
        t.val[u] = t.val[succ];
        t.right[u] = deleteNodeRecursive(t, t.right[u], t.val[succ]);
    }
    return u;
}

// Approach 2 (Fastest O(1)-Space): Iterative Parent-Tracked 3-Case Delete — O(h) time, O(1) space
int deleteNodeIterative(TreeArena &t, int root, int key) {
    int curr = root;
    int parent = -1;
    while (curr != -1 && t.val[curr] != key) {
        parent = curr;
        curr = (key < t.val[curr]) ? t.left[curr] : t.right[curr];
    }
    if (curr == -1) return root;

    // Case 3: two children -> replace with inorder successor and reduce to Case 1 or 2
    if (t.left[curr] != -1 && t.right[curr] != -1) {
        int succParent = curr;
        int succ = t.right[curr];
        while (t.left[succ] != -1) {
            succParent = succ;
            succ = t.left[succ];
        }
        t.val[curr] = t.val[succ];
        curr = succ;
        parent = succParent;
    }

    int child = (t.left[curr] != -1) ? t.left[curr] : t.right[curr];
    if (parent == -1) return child;
    if (t.left[parent] == curr) t.left[parent] = child;
    else t.right[parent] = child;
    return root;
}

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

int buildSample(TreeArena &t) {
    int n5 = t.newNode(5);
    int n3 = t.newNode(3);
    int n6 = t.newNode(6);
    int n2 = t.newNode(2);
    int n4 = t.newNode(4);
    int n7 = t.newNode(7);
    t.left[n5] = n3;
    t.right[n5] = n6;
    t.left[n3] = n2;
    t.right[n3] = n4;
    t.right[n6] = n7;
    return n5;
}

int main() {
    TreeArena t1;
    int r1 = buildSample(t1);
    r1 = deleteNodeRecursive(t1, r1, 3);
    r1 = deleteNodeRecursive(t1, r1, 5);
    r1 = deleteNodeRecursive(t1, r1, 999); // missing key
    vector<int> out1;
    inOrder(t1, r1, out1);
    vector<int> expected = {2, 4, 6, 7};
    assert(out1 == expected);

    TreeArena t2;
    int r2 = buildSample(t2);
    r2 = deleteNodeIterative(t2, r2, 3);
    r2 = deleteNodeIterative(t2, r2, 5);
    r2 = deleteNodeIterative(t2, r2, 999);
    vector<int> out2;
    inOrder(t2, r2, out2);
    assert(out2 == expected);

    // Single-node root deletion
    TreeArena single;
    int sr = single.newNode(10);
    assert(deleteNodeIterative(single, sr, 10) == -1);

    cout << "LC #450 Delete Node in a BST: Recursive & Iterative passed\n";
    return 0;
}
