#include <cassert>
#include <cmath>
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

int buildBSTRec(TreeArena &t, vector<int> &nums, int lo, int hi) {
    if (lo > hi) return -1;
    int mid = lo + (hi - lo) / 2;
    int u = t.newNode(nums[mid]);
    t.left[u] = buildBSTRec(t, nums, lo, mid - 1);
    t.right[u] = buildBSTRec(t, nums, mid + 1, hi);
    return u;
}

// Approach 1: Recursive Midpoint Divide & Conquer — O(n) time, O(log n) stack space
int sortedArrayToBSTRecursive(TreeArena &t, vector<int> &nums) {
    if (nums.empty()) return -1;
    return buildBSTRec(t, nums, 0, (int)nums.size() - 1);
}

struct BuildFrame {
    int parent;
    bool isLeft;
    int lo;
    int hi;
};

// Approach 2: Iterative Explicit Range-Stack Builder — O(n) time, O(log n) explicit stack
int sortedArrayToBSTIterative(TreeArena &t, vector<int> &nums) {
    if (nums.empty()) return -1;
    int root = -1;
    stack<BuildFrame> st;
    st.push({-1, false, 0, (int)nums.size() - 1});

    while (!st.empty()) {
        BuildFrame f = st.top();
        st.pop();
        if (f.lo > f.hi) continue;
        int mid = f.lo + (f.hi - f.lo) / 2;
        int u = t.newNode(nums[mid]);
        if (f.parent == -1) root = u;
        else if (f.isLeft) t.left[f.parent] = u;
        else t.right[f.parent] = u;

        st.push({u, false, mid + 1, f.hi});
        st.push({u, true, f.lo, mid - 1});
    }
    return root;
}

int checkBalanced(TreeArena &t, int u) {
    if (u == -1) return 0;
    int lh = checkBalanced(t, t.left[u]);
    int rh = checkBalanced(t, t.right[u]);
    if (lh == -1 || rh == -1 || abs(lh - rh) > 1) return -1;
    return 1 + (lh > rh ? lh : rh);
}

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

int main() {
    vector<int> emptyNums;
    TreeArena tEmpty;
    assert(sortedArrayToBSTRecursive(tEmpty, emptyNums) == -1);
    assert(sortedArrayToBSTIterative(tEmpty, emptyNums) == -1);

    vector<int> nums = {-10, -3, 0, 5, 9};
    TreeArena tRec;
    int rRec = sortedArrayToBSTRecursive(tRec, nums);
    assert(checkBalanced(tRec, rRec) != -1);
    vector<int> inRec;
    inOrder(tRec, rRec, inRec);
    assert(inRec == nums);

    TreeArena tIter;
    int rIter = sortedArrayToBSTIterative(tIter, nums);
    assert(checkBalanced(tIter, rIter) != -1);
    vector<int> inIter;
    inOrder(tIter, rIter, inIter);
    assert(inIter == nums);

    // Even length test
    vector<int> evenNums = {1, 2, 3, 4, 5, 6};
    TreeArena tEven;
    int rEven = sortedArrayToBSTIterative(tEven, evenNums);
    assert(checkBalanced(tEven, rEven) != -1);
    vector<int> inEven;
    inOrder(tEven, rEven, inEven);
    assert(inEven == evenNums);

    cout << "LC #108 Sorted Array to BST: Recursive & Iterative passed\n";
    return 0;
}
