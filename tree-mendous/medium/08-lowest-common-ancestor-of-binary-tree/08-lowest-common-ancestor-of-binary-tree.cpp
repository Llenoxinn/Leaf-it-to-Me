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

bool findPath(TreeArena &t, int u, int target, vector<int> &path) {
    if (u == -1) return false;
    path.push_back(u);
    if (u == target) return true;
    if (findPath(t, t.left[u], target, path) || findPath(t, t.right[u], target, path)) {
        return true;
    }
    path.pop_back();
    return false;
}

// Approach 1: Root-to-Node Path Recording + Prefix Match — O(n) time, O(h) aux vectors
int lcaPathMatch(TreeArena &t, int root, int p, int q) {
    vector<int> pathP, pathQ;
    if (!findPath(t, root, p, pathP) || !findPath(t, root, q, pathQ)) return -1;
    int i = 0;
    while (i < (int)pathP.size() && i < (int)pathQ.size() && pathP[i] == pathQ[i]) {
        i++;
    }
    return pathP[i - 1];
}

// Approach 2 (Fastest Optimal): Single-Pass Bottom-Up Postorder — O(n) time, O(h) stack only
int lcaPostorder(TreeArena &t, int u, int p, int q) {
    if (u == -1 || u == p || u == q) return u;
    int leftRes = lcaPostorder(t, t.left[u], p, q);
    int rightRes = lcaPostorder(t, t.right[u], p, q);
    if (leftRes != -1 && rightRes != -1) return u;
    return leftRes != -1 ? leftRes : rightRes;
}

int main() {
    TreeArena t;
    int n3 = t.newNode(3);
    int n5 = t.newNode(5);
    int n1 = t.newNode(1);
    int n6 = t.newNode(6);
    int n2 = t.newNode(2);
    int n0 = t.newNode(0);
    int n8 = t.newNode(8);
    int n7 = t.newNode(7);
    int n4 = t.newNode(4);

    t.left[n3] = n5; t.right[n3] = n1;
    t.left[n5] = n6; t.right[n5] = n2;
    t.left[n2] = n7; t.right[n2] = n4;
    t.left[n1] = n0; t.right[n1] = n8;

    assert(lcaPathMatch(t, n3, n5, n1) == n3);
    assert(lcaPostorder(t, n3, n5, n1) == n3);

    assert(lcaPathMatch(t, n3, n5, n4) == n5);
    assert(lcaPostorder(t, n3, n5, n4) == n5);

    assert(lcaPathMatch(t, n3, n6, n4) == n5);
    assert(lcaPostorder(t, n3, n6, n4) == n5);

    assert(lcaPathMatch(t, n3, n7, n7) == n7);
    assert(lcaPostorder(t, n3, n7, n7) == n7);

    cout << "LC #236 LCA of a Binary Tree: PathMatch & Postorder passed\n";
    return 0;
}
