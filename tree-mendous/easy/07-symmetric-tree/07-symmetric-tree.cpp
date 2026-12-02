#include <cassert>
#include <iostream>
#include <queue>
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

bool isMirrorDFS(TreeArena &t, int a, int b) {
    if (a == -1 && b == -1) return true;
    if (a == -1 || b == -1) return false;
    if (t.val[a] != t.val[b]) return false;
    return isMirrorDFS(t, t.left[a], t.right[b]) &&
           isMirrorDFS(t, t.right[a], t.left[b]);
}

// Approach 1: Recursive Mirror-Pair DFS — O(n) time, O(h) stack space
bool isSymmetricDFS(TreeArena &t, int root) {
    if (root == -1) return true;
    return isMirrorDFS(t, t.left[root], t.right[root]);
}

struct MirrorPair {
    int a;
    int b;
};

// Approach 2: Iterative Mirror-Pair Queue BFS — O(n) time, O(w) space
bool isSymmetricBFS(TreeArena &t, int root) {
    if (root == -1) return true;
    queue<MirrorPair> q;
    q.push({t.left[root], t.right[root]});
    while (!q.empty()) {
        MirrorPair cur = q.front();
        q.pop();
        if (cur.a == -1 && cur.b == -1) continue;
        if (cur.a == -1 || cur.b == -1) return false;
        if (t.val[cur.a] != t.val[cur.b]) return false;
        q.push({t.left[cur.a], t.right[cur.b]});
        q.push({t.right[cur.a], t.left[cur.b]});
    }
    return true;
}

int main() {
    TreeArena emptyTree;
    assert(isSymmetricDFS(emptyTree, -1));
    assert(isSymmetricBFS(emptyTree, -1));

    TreeArena single;
    int s0 = single.newNode(1);
    assert(isSymmetricDFS(single, s0));
    assert(isSymmetricBFS(single, s0));

    TreeArena sym;
    int s1 = sym.newNode(1);
    int s2l = sym.newNode(2);
    int s2r = sym.newNode(2);
    int s3l = sym.newNode(3);
    int s4l = sym.newNode(4);
    int s4r = sym.newNode(4);
    int s3r = sym.newNode(3);
    sym.left[s1] = s2l;
    sym.right[s1] = s2r;
    sym.left[s2l] = s3l;
    sym.right[s2l] = s4l;
    sym.left[s2r] = s4r;
    sym.right[s2r] = s3r;
    assert(isSymmetricDFS(sym, s1));
    assert(isSymmetricBFS(sym, s1));

    TreeArena asym;
    int a1 = asym.newNode(1);
    int a2l = asym.newNode(2);
    int a2r = asym.newNode(2);
    int a3l = asym.newNode(3);
    int a3r = asym.newNode(3);
    asym.left[a1] = a2l;
    asym.right[a1] = a2r;
    asym.right[a2l] = a3l;
    asym.right[a2r] = a3r;
    assert(!isSymmetricDFS(asym, a1));
    assert(!isSymmetricBFS(asym, a1));

    cout << "LC #101 Symmetric Tree: DFS & BFS passed\n";
    return 0;
}
