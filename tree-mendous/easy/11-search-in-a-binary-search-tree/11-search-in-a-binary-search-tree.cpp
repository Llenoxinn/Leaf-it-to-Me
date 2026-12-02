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

// Approach 1: Recursive BST Search — O(h) time, O(h) stack space
int searchBSTRecursive(TreeArena &t, int u, int target) {
    if (u == -1 || t.val[u] == target) return u;
    if (target < t.val[u]) return searchBSTRecursive(t, t.left[u], target);
    return searchBSTRecursive(t, t.right[u], target);
}

// Approach 2 (Fastest Optimal): Iterative BST Search — O(h) time, O(1) space
int searchBSTIterative(TreeArena &t, int root, int target) {
    int curr = root;
    while (curr != -1) {
        if (t.val[curr] == target) return curr;
        curr = (target < t.val[curr]) ? t.left[curr] : t.right[curr];
    }
    return -1;
}

int main() {
    TreeArena t;
    int n4 = t.newNode(4);
    int n2 = t.newNode(2);
    int n7 = t.newNode(7);
    int n1 = t.newNode(1);
    int n3 = t.newNode(3);
    t.left[n4] = n2;
    t.right[n4] = n7;
    t.left[n2] = n1;
    t.right[n2] = n3;

    assert(searchBSTRecursive(t, n4, 2) == n2);
    assert(searchBSTIterative(t, n4, 2) == n2);
    assert(searchBSTRecursive(t, n4, 3) == n3);
    assert(searchBSTIterative(t, n4, 3) == n3);
    assert(searchBSTRecursive(t, n4, 5) == -1);
    assert(searchBSTIterative(t, n4, 5) == -1);
    assert(searchBSTIterative(t, -1, 4) == -1);

    cout << "LC #700 Search in a BST: Recursive & Iterative passed\n";
    return 0;
}
