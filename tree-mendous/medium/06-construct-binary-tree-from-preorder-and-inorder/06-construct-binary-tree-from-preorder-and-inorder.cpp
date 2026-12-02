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

int buildLinearHelper(TreeArena &t, vector<int> &pre, vector<int> &in,
                      int &preIdx, int inL, int inR) {
    if (inL > inR) return -1;
    int rootVal = pre[preIdx++];
    int root = t.newNode(rootVal);
    int mid = inL;
    while (mid <= inR && in[mid] != rootVal) mid++;
    t.left[root] = buildLinearHelper(t, pre, in, preIdx, inL, mid - 1);
    t.right[root] = buildLinearHelper(t, pre, in, preIdx, mid + 1, inR);
    return root;
}

// Approach 1: Divide & Conquer with Linear Inorder Scan — O(n^2) worst, zero hash map
int buildTreeLinear(TreeArena &t, vector<int> &pre, vector<int> &in) {
    int preIdx = 0;
    return buildLinearHelper(t, pre, in, preIdx, 0, (int)in.size() - 1);
}

int buildStopHelper(TreeArena &t, vector<int> &pre, vector<int> &in,
                    int &preIdx, int &inIdx, bool hasStop, int stopVal) {
    if (preIdx >= (int)pre.size()) return -1;
    if (hasStop && in[inIdx] == stopVal) {
        inIdx++;
        return -1;
    }
    int rootVal = pre[preIdx++];
    int root = t.newNode(rootVal);
    t.left[root] = buildStopHelper(t, pre, in, preIdx, inIdx, true, rootVal);
    t.right[root] = buildStopHelper(t, pre, in, preIdx, inIdx, hasStop, stopVal);
    return root;
}

// Approach 2 (Fastest Optimal, Zero Map): Stop-Boundary DFS — O(n) time, O(h) space
int buildTreeStopBoundary(TreeArena &t, vector<int> &pre, vector<int> &in) {
    int preIdx = 0;
    int inIdx = 0;
    return buildStopHelper(t, pre, in, preIdx, inIdx, false, 0);
}

void postOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    postOrder(t, t.left[u], out);
    postOrder(t, t.right[u], out);
    out.push_back(t.val[u]);
}

int main() {
    vector<int> pre = {3, 9, 20, 15, 7};
    vector<int> in = {9, 3, 15, 20, 7};
    vector<int> expPost = {9, 15, 7, 20, 3};

    TreeArena t1, t2;
    int r1 = buildTreeLinear(t1, pre, in);
    int r2 = buildTreeStopBoundary(t2, pre, in);
    vector<int> p1, p2;
    postOrder(t1, r1, p1);
    postOrder(t2, r2, p2);
    assert(p1 == expPost);
    assert(p2 == expPost);

    // Left-skewed tree with complex inner right child: pre=[1,2,3,4], in=[2,3,1,4]
    vector<int> pre2 = {1, 2, 3, 4};
    vector<int> in2 = {2, 3, 1, 4};
    vector<int> expPost2 = {3, 2, 4, 1};
    TreeArena t3, t4;
    int r3 = buildTreeLinear(t3, pre2, in2);
    int r4 = buildTreeStopBoundary(t4, pre2, in2);
    vector<int> p3, p4;
    postOrder(t3, r3, p3);
    postOrder(t4, r4, p4);
    assert(p3 == expPost2 && p4 == expPost2);

    // Single node
    vector<int> preS = {-1};
    vector<int> inS = {-1};
    TreeArena ts;
    int rs = buildTreeStopBoundary(ts, preS, inS);
    assert(rs != -1 && ts.val[rs] == -1 && ts.left[rs] == -1 && ts.right[rs] == -1);

    cout << "LC #105 Construct Binary Tree (Pre+In): Linear & Stop-Boundary passed\n";
    return 0;
}
