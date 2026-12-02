#include <cassert>
#include <iostream>
#include <stack>
#include <string>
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

int parseRec(TreeArena &t, string &s, int &pos, int expectedDepth) {
    if (pos >= (int)s.size()) return -1;
    int dashes = 0;
    while (pos + dashes < (int)s.size() && s[pos + dashes] == '-') dashes++;
    if (dashes != expectedDepth) return -1;

    pos += dashes;
    int num = 0;
    while (pos < (int)s.size() && s[pos] >= '0' && s[pos] <= '9') {
        num = num * 10 + (s[pos] - '0');
        pos++;
    }
    int u = t.newNode(num);
    t.left[u] = parseRec(t, s, pos, expectedDepth + 1);
    t.right[u] = parseRec(t, s, pos, expectedDepth + 1);
    return u;
}

// Approach 1: Recursive Depth-Lookahead Parser — O(L) time, O(h) call stack
int recoverPreorderRecursive(TreeArena &t, string traversal) {
    int pos = 0;
    return parseRec(t, traversal, pos, 0);
}

// Approach 2 (Fastest Optimal): Iterative Monotonic Depth Stack — O(L) time, O(h) stack
int recoverPreorderStack(TreeArena &t, string traversal) {
    if (traversal.empty()) return -1;
    stack<int> st;
    int root = -1;
    int i = 0;
    int n = (int)traversal.size();

    while (i < n) {
        int depth = 0;
        while (i < n && traversal[i] == '-') {
            depth++;
            i++;
        }
        int num = 0;
        while (i < n && traversal[i] >= '0' && traversal[i] <= '9') {
            num = num * 10 + (traversal[i] - '0');
            i++;
        }
        int u = t.newNode(num);
        while ((int)st.size() > depth) st.pop();
        if (!st.empty()) {
            int p = st.top();
            if (t.left[p] == -1) t.left[p] = u;
            else t.right[p] = u;
        } else {
            root = u;
        }
        st.push(u);
    }
    return root;
}

bool isSame(TreeArena &a, int p, TreeArena &b, int q) {
    if (p == -1 && q == -1) return true;
    if (p == -1 || q == -1) return false;
    return a.val[p] == b.val[q] &&
           isSame(a, a.left[p], b, b.left[q]) &&
           isSame(a, a.right[p], b, b.right[q]);
}

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

int main() {
    TreeArena t1, t2;
    string s1 = "1-2--3--4-5--6--7";
    int r1 = recoverPreorderRecursive(t1, s1);
    int r2 = recoverPreorderStack(t2, s1);
    assert(isSame(t1, r1, t2, r2));
    vector<int> in1;
    inOrder(t1, r1, in1);
    vector<int> exp1 = {3, 2, 4, 1, 6, 5, 7};
    assert(in1 == exp1);

    // Multi-digit & skewed left chains
    TreeArena t3, t4;
    string s2 = "1-401--349---90--88";
    int r3 = recoverPreorderRecursive(t3, s2);
    int r4 = recoverPreorderStack(t4, s2);
    assert(isSame(t3, r3, t4, r4));
    vector<int> in2;
    inOrder(t3, r3, in2);
    vector<int> exp2 = {90, 349, 401, 88, 1};
    assert(in2 == exp2);

    // Deep single-child skew
    TreeArena t5, t6;
    string s3 = "1-2--3---4-5--6---7";
    int r5 = recoverPreorderRecursive(t5, s3);
    int r6 = recoverPreorderStack(t6, s3);
    assert(isSame(t5, r5, t6, r6));
    assert(t5.val[t5.left[t5.left[t5.left[r5]]]] == 4);

    cout << "LC #1028 Recover Tree From Preorder: Recursive & Stack passed\n";
    return 0;
}
