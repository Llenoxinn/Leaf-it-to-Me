#include <cassert>
#include <climits>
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

int maxGainDFS(TreeArena &t, int u, int &best) {
    if (u == -1) return 0;
    int lg = maxGainDFS(t, t.left[u], best);
    if (lg < 0) lg = 0;
    int rg = maxGainDFS(t, t.right[u], best);
    if (rg < 0) rg = 0;

    int through = t.val[u] + lg + rg;
    if (through > best) best = through;
    return t.val[u] + (lg > rg ? lg : rg);
}

// Approach 1: Recursive Clamped-Gain DFS — O(n) time, O(h) call stack
int maxPathSumDFS(TreeArena &t, int root) {
    int best = INT_MIN;
    maxGainDFS(t, root, best);
    return best;
}

struct PostFrame {
    int u;
    bool ready;
};

// Approach 2: Iterative Postorder Stack DP — O(n) time, O(n) stack + gain[] (stack-safe)
int maxPathSumIterative(TreeArena &t, int root) {
    if (root == -1) return 0;
    vector<int> gain(t.val.size(), 0);
    stack<PostFrame> st;
    st.push({root, false});
    int best = INT_MIN;

    while (!st.empty()) {
        PostFrame f = st.top();
        st.pop();
        if (f.u == -1) continue;
        if (f.ready) {
            int lg = (t.left[f.u] != -1 && gain[t.left[f.u]] > 0) ? gain[t.left[f.u]] : 0;
            int rg = (t.right[f.u] != -1 && gain[t.right[f.u]] > 0) ? gain[t.right[f.u]] : 0;
            int through = t.val[f.u] + lg + rg;
            if (through > best) best = through;
            gain[f.u] = t.val[f.u] + (lg > rg ? lg : rg);
        } else {
            st.push({f.u, true});
            if (t.right[f.u] != -1) st.push({t.right[f.u], false});
            if (t.left[f.u] != -1) st.push({t.left[f.u], false});
        }
    }
    return best;
}

int main() {
    TreeArena t;
    int nM10 = t.newNode(-10);
    int n9 = t.newNode(9);
    int n20 = t.newNode(20);
    int n15 = t.newNode(15);
    int n7 = t.newNode(7);
    t.left[nM10] = n9;
    t.right[nM10] = n20;
    t.left[n20] = n15;
    t.right[n20] = n7;
    assert(maxPathSumDFS(t, nM10) == 42);
    assert(maxPathSumIterative(t, nM10) == 42);

    // All-negative nodes
    TreeArena neg;
    int g3 = neg.newNode(-3);
    int g5 = neg.newNode(-5);
    int g2 = neg.newNode(-2);
    neg.left[g3] = g5;
    neg.right[g3] = g2;
    assert(maxPathSumDFS(neg, g3) == -2);
    assert(maxPathSumIterative(neg, g3) == -2);

    // Fork at non-root negative bridge vs positive child
    TreeArena tr;
    int a1 = tr.newNode(2);
    int a2 = tr.newNode(-1);
    tr.left[a1] = a2;
    assert(maxPathSumDFS(tr, a1) == 2);
    assert(maxPathSumIterative(tr, a1) == 2);

    cout << "LC #124 Binary Tree Maximum Path Sum: DFS & Iterative passed\n";
    return 0;
}
