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

void findMaxValDFS(TreeArena &t, int u, int &maxV) {
    if (u == -1) return;
    if (t.val[u] > maxV) maxV = t.val[u];
    findMaxValDFS(t, t.left[u], maxV);
    findMaxValDFS(t, t.right[u], maxV);
}

void eulerDFS(TreeArena &t, int u, int depth, int &timer,
              vector<int> &tin, vector<int> &tout, vector<int> &depthAt) {
    if (u == -1) return;
    int v = t.val[u];
    timer++;
    tin[v] = timer;
    depthAt[timer] = depth;
    eulerDFS(t, t.left[u], depth + 1, timer, tin, tout, depthAt);
    eulerDFS(t, t.right[u], depth + 1, timer, tin, tout, depthAt);
    tout[v] = timer;
}

// Approach 1: Euler Tour + Prefix/Suffix Max Depth — O(n + q) time, O(n) space
vector<int> treeQueriesEuler(TreeArena &t, int root, vector<int> &queries) {
    int maxV = 0;
    findMaxValDFS(t, root, maxV);
    int nNodes = (int)t.val.size();

    vector<int> tin(maxV + 1, 0);
    vector<int> tout(maxV + 1, 0);
    vector<int> depthAt(nNodes + 2, 0);
    int timer = 0;
    eulerDFS(t, root, 0, timer, tin, tout, depthAt);

    vector<int> prefMax(timer + 2, 0);
    vector<int> sufMax(timer + 2, 0);
    for (int i = 1; i <= timer; i++) {
        prefMax[i] = (depthAt[i] > prefMax[i - 1]) ? depthAt[i] : prefMax[i - 1];
    }
    for (int i = timer; i >= 1; i--) {
        sufMax[i] = (depthAt[i] > sufMax[i + 1]) ? depthAt[i] : sufMax[i + 1];
    }

    vector<int> res;
    for (int i = 0; i < (int)queries.size(); i++) {
        int q = queries[i];
        int lBest = prefMax[tin[q] - 1];
        int rBest = sufMax[tout[q] + 1];
        res.push_back(lBest > rBest ? lBest : rBest);
    }
    return res;
}

void sweepLR(TreeArena &t, int u, int depth, int &maxH, vector<int> &ans) {
    if (u == -1) return;
    int v = t.val[u];
    if (maxH > ans[v]) ans[v] = maxH;
    if (depth > maxH) maxH = depth;
    sweepLR(t, t.left[u], depth + 1, maxH, ans);
    sweepLR(t, t.right[u], depth + 1, maxH, ans);
}

void sweepRL(TreeArena &t, int u, int depth, int &maxH, vector<int> &ans) {
    if (u == -1) return;
    int v = t.val[u];
    if (maxH > ans[v]) ans[v] = maxH;
    if (depth > maxH) maxH = depth;
    sweepRL(t, t.right[u], depth + 1, maxH, ans);
    sweepRL(t, t.left[u], depth + 1, maxH, ans);
}

// Approach 2 (Fastest Optimal): Two-Pass L->R & R->L Preorder Max-Height Sweep — O(n + q)
vector<int> treeQueriesTwoPass(TreeArena &t, int root, vector<int> &queries) {
    int maxV = 0;
    findMaxValDFS(t, root, maxV);
    vector<int> ans(maxV + 1, 0);

    int maxH = 0;
    sweepLR(t, root, 0, maxH, ans);
    maxH = 0;
    sweepRL(t, root, 0, maxH, ans);

    vector<int> res;
    for (int i = 0; i < (int)queries.size(); i++) {
        res.push_back(ans[queries[i]]);
    }
    return res;
}

int main() {
    // Example 1
    TreeArena t1;
    int a1 = t1.newNode(1);
    int a3 = t1.newNode(3);
    int a4 = t1.newNode(4);
    int a2 = t1.newNode(2);
    int a6 = t1.newNode(6);
    int a5 = t1.newNode(5);
    int a7 = t1.newNode(7);
    t1.left[a1] = a3; t1.right[a1] = a4;
    t1.left[a3] = a2;
    t1.left[a4] = a6; t1.right[a4] = a5;
    t1.right[a5] = a7;

    vector<int> q1 = {4, 3, 7};
    vector<int> exp1 = {2, 3, 2};
    assert(treeQueriesEuler(t1, a1, q1) == exp1);
    assert(treeQueriesTwoPass(t1, a1, q1) == exp1);

    // Example 2
    TreeArena t2;
    int b5 = t2.newNode(5);
    int b8 = t2.newNode(8);
    int b9 = t2.newNode(9);
    int b2 = t2.newNode(2);
    int b1 = t2.newNode(1);
    int b3 = t2.newNode(3);
    int b7 = t2.newNode(7);
    int b4 = t2.newNode(4);
    int b6 = t2.newNode(6);
    t2.left[b5] = b8; t2.right[b5] = b9;
    t2.left[b8] = b2; t2.right[b8] = b1;
    t2.left[b9] = b3; t2.right[b9] = b7;
    t2.left[b2] = b4; t2.right[b2] = b6;

    vector<int> q2 = {3, 2, 4, 8};
    vector<int> exp2 = {3, 2, 3, 2};
    assert(treeQueriesEuler(t2, b5, q2) == exp2);
    assert(treeQueriesTwoPass(t2, b5, q2) == exp2);

    cout << "LC #2458 Height After Subtree Removal: Euler & TwoPass passed\n";
    return 0;
}
