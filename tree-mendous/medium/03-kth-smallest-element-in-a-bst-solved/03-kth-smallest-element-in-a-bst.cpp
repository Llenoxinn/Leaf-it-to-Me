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

// Approach 1: Iterative Inorder Stack Early-Stop — O(h + k) time, O(h) space
int kthSmallestStack(TreeArena &t, int root, int k) {
    stack<int> st;
    int curr = root;
    while (curr != -1 || !st.empty()) {
        while (curr != -1) {
            st.push(curr);
            curr = t.left[curr];
        }
        curr = st.top();
        st.pop();
        k--;
        if (k == 0) return t.val[curr];
        curr = t.right[curr];
    }
    return -1;
}

// Approach 2 (O(1)-Space): Morris Inorder — O(n) time, O(1) aux space
// Completes loop so every temporary thread is cleanly restored.
int kthSmallestMorris(TreeArena &t, int root, int k) {
    int curr = root;
    int rem = k;
    int ans = -1;

    while (curr != -1) {
        if (t.left[curr] == -1) {
            rem--;
            if (rem == 0) ans = t.val[curr];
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
                rem--;
                if (rem == 0) ans = t.val[curr];
                curr = t.right[curr];
            }
        }
    }
    return ans;
}

int main() {
    TreeArena t;
    int n5 = t.newNode(5);
    int n3 = t.newNode(3);
    int n6 = t.newNode(6);
    int n2 = t.newNode(2);
    int n4 = t.newNode(4);
    int n1 = t.newNode(1);
    t.left[n5] = n3;
    t.right[n5] = n6;
    t.left[n3] = n2;
    t.right[n3] = n4;
    t.left[n2] = n1;

    assert(kthSmallestStack(t, n5, 1) == 1);
    assert(kthSmallestStack(t, n5, 3) == 3);
    assert(kthSmallestStack(t, n5, 6) == 6);

    assert(kthSmallestMorris(t, n5, 1) == 1);
    assert(kthSmallestMorris(t, n5, 3) == 3);
    assert(kthSmallestMorris(t, n5, 6) == 6);
    // Verify Morris did not corrupt links
    assert(t.right[n1] == -1 && t.right[n4] == -1);
    assert(kthSmallestStack(t, n5, 4) == 4);

    cout << "LC #230 Kth Smallest in a BST: Stack & Morris passed\n";
    return 0;
}
