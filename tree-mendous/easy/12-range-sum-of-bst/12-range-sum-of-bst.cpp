#include <cassert>
#include <iostream>
#include <stack>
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

void inorderSumHelper(TreeArena &t, int u, int low, int high, int &total) {
    if (u == -1) return;
    inorderSumHelper(t, t.left[u], low, high, total);
    if (t.val[u] >= low && t.val[u] <= high) total += t.val[u];
    inorderSumHelper(t, t.right[u], low, high, total);
}

// Approach 1: Full Inorder Traversal — O(n) time, O(h) stack space
int rangeSumInorder(TreeArena &t, int root, int low, int high) {
    int total = 0;
    inorderSumHelper(t, root, low, high, total);
    return total;
}

// Approach 2 (Fastest Optimal): Pruned Iterative Stack BST DFS — O(h + k) time, O(h) space
int rangeSumPrunedStack(TreeArena &t, int root, int low, int high) {
    if (root == -1) return 0;
    stack<int> st;
    st.push(root);
    int total = 0;
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        if (t.val[u] >= low && t.val[u] <= high) total += t.val[u];
        if (t.val[u] > low && t.left[u] != -1) st.push(t.left[u]);
        if (t.val[u] < high && t.right[u] != -1) st.push(t.right[u]);
    }
    return total;
}

int main() {
    TreeArena t;
    int n10 = t.newNode(10);
    int n5 = t.newNode(5);
    int n15 = t.newNode(15);
    int n3 = t.newNode(3);
    int n7 = t.newNode(7);
    int n18 = t.newNode(18);
    t.left[n10] = n5;
    t.right[n10] = n15;
    t.left[n5] = n3;
    t.right[n5] = n7;
    t.right[n15] = n18;

    assert(rangeSumInorder(t, n10, 7, 15) == 32);
    assert(rangeSumPrunedStack(t, n10, 7, 15) == 32);

    assert(rangeSumInorder(t, n10, 6, 10) == 17);
    assert(rangeSumPrunedStack(t, n10, 6, 10) == 17);

    assert(rangeSumInorder(t, n10, 100, 200) == 0);
    assert(rangeSumPrunedStack(t, n10, 100, 200) == 0);
    assert(rangeSumPrunedStack(t, -1, 1, 10) == 0);

    cout << "LC #938 Range Sum of BST: Inorder & PrunedStack passed\n";
    return 0;
}
