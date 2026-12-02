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

int buildLinearHelper(TreeArena &t, vector<int> &in, vector<int> &post,
                      int &postIdx, int inL, int inR) {
    if (inL > inR) return -1;
    int rootVal = post[postIdx--];
    int root = t.newNode(rootVal);
    int mid = inL;
    while (mid <= inR && in[mid] != rootVal) mid++;
    // Reading postorder backwards requires building RIGHT before LEFT
    t.right[root] = buildLinearHelper(t, in, post, postIdx, mid + 1, inR);
    t.left[root] = buildLinearHelper(t, in, post, postIdx, inL, mid - 1);
    return root;
}

// Approach 1: Divide & Conquer Linear Scan — O(n^2) worst time, zero map
int buildInPostLinear(TreeArena &t, vector<int> &in, vector<int> &post) {
    int postIdx = (int)post.size() - 1;
    return buildLinearHelper(t, in, post, postIdx, 0, (int)in.size() - 1);
}

int buildRevStopHelper(TreeArena &t, vector<int> &in, vector<int> &post,
                       int &inIdx, int &postIdx, bool hasStop, int stopVal) {
    if (postIdx < 0) return -1;
    if (hasStop && in[inIdx] == stopVal) {
        inIdx--;
        return -1;
    }
    int rootVal = post[postIdx--];
    int root = t.newNode(rootVal);
    t.right[root] = buildRevStopHelper(t, in, post, inIdx, postIdx, true, rootVal);
    t.left[root] = buildRevStopHelper(t, in, post, inIdx, postIdx, hasStop, stopVal);
    return root;
}

// Approach 2 (Fastest Optimal, Zero Map): Reverse Stop-Boundary DFS — O(n) time, O(h) space
int buildInPostStopBoundary(TreeArena &t, vector<int> &in, vector<int> &post) {
    int inIdx = (int)in.size() - 1;
    int postIdx = (int)post.size() - 1;
    return buildRevStopHelper(t, in, post, inIdx, postIdx, false, 0);
}

void preOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    out.push_back(t.val[u]);
    preOrder(t, t.left[u], out);
    preOrder(t, t.right[u], out);
}

int main() {
    vector<int> in1 = {9, 3, 15, 20, 7};
    vector<int> post1 = {9, 15, 7, 20, 3};
    vector<int> expPre1 = {3, 9, 20, 15, 7};

    TreeArena t1, t2;
    int r1 = buildInPostLinear(t1, in1, post1);
    int r2 = buildInPostStopBoundary(t2, in1, post1);
    vector<int> p1, p2;
    preOrder(t1, r1, p1);
    preOrder(t2, r2, p2);
    assert(p1 == expPre1 && p2 == expPre1);

    // Complex skewed case: in=[0, 2, 3, 1, 4], post=[0, 3, 2, 4, 1] -> pre=[1, 2, 0, 3, 4]
    vector<int> in2 = {0, 2, 3, 1, 4};
    vector<int> post2 = {0, 3, 2, 4, 1};
    vector<int> expPre2 = {1, 2, 0, 3, 4};
    TreeArena t3, t4;
    int r3 = buildInPostLinear(t3, in2, post2);
    int r4 = buildInPostStopBoundary(t4, in2, post2);
    vector<int> p3, p4;
    preOrder(t3, r3, p3);
    preOrder(t4, r4, p4);
    assert(p3 == expPre2 && p4 == expPre2);

    cout << "LC #106 Construct Binary Tree (In+Post): Linear & Stop-Boundary passed\n";
    return 0;
}
