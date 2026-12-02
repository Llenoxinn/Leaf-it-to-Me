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

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

// Approach 1: Inorder Flatten + Two Pointers — O(n) time, O(n) space
bool findTargetFlatten(TreeArena &t, int root, int k) {
    vector<int> nums;
    inOrder(t, root, nums);
    int l = 0, r = (int)nums.size() - 1;
    while (l < r) {
        long long sum = (long long)nums[l] + nums[r];
        if (sum == k) return true;
        if (sum < k) l++;
        else r--;
    }
    return false;
}

struct BSTStepIter {
    stack<int> st;
    bool forward;

    void init(TreeArena &t, int root, bool isForward) {
        forward = isForward;
        pushSpine(t, root);
    }

    void pushSpine(TreeArena &t, int u) {
        while (u != -1) {
            st.push(u);
            u = forward ? t.left[u] : t.right[u];
        }
    }

    int next(TreeArena &t) {
        int u = st.top();
        st.pop();
        pushSpine(t, forward ? t.right[u] : t.left[u]);
        return t.val[u];
    }
};

// Approach 2 (Fastest O(h)-Space): Dual Stack BST Iterators — O(n) time, O(h) space
bool findTargetDualIterators(TreeArena &t, int root, int k) {
    if (root == -1) return false;
    BSTStepIter fwd, bwd;
    fwd.init(t, root, true);
    bwd.init(t, root, false);

    int lo = fwd.next(t);
    int hi = bwd.next(t);
    while (lo < hi) {
        long long sum = (long long)lo + hi;
        if (sum == k) return true;
        if (sum < k) lo = fwd.next(t);
        else hi = bwd.next(t);
    }
    return false;
}

int main() {
    TreeArena emptyTree;
    assert(!findTargetFlatten(emptyTree, -1, 0));
    assert(!findTargetDualIterators(emptyTree, -1, 0));

    TreeArena single;
    int s = single.newNode(5);
    assert(!findTargetFlatten(single, s, 10)); // cannot reuse single node
    assert(!findTargetDualIterators(single, s, 10));

    TreeArena t;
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

    assert(findTargetFlatten(t, n5, 9));
    assert(findTargetDualIterators(t, n5, 9));
    assert(findTargetFlatten(t, n5, 10));
    assert(findTargetDualIterators(t, n5, 10));
    assert(!findTargetFlatten(t, n5, 28));
    assert(!findTargetDualIterators(t, n5, 28));
    assert(!findTargetDualIterators(t, n5, 14)); // 7 + 7 not allowed

    cout << "LC #653 Two Sum IV (BST): Flatten & DualIterators passed\n";
    return 0;
}
