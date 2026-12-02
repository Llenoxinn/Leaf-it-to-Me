#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

#define INF_CAM 100000000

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

struct CamDP {
    int covByParent;
    int covNoParent;
    int hasCam;
};

int min2(int a, int b) { return a < b ? a : b; }
int min3(int a, int b, int c) { return min2(a, min2(b, c)); }

CamDP solveCamDP(TreeArena &t, int u) {
    if (u == -1) return {0, 0, INF_CAM};
    CamDP L = solveCamDP(t, t.left[u]);
    CamDP R = solveCamDP(t, t.right[u]);

    int bestL = min3(L.covByParent, L.covNoParent, L.hasCam);
    int bestR = min3(R.covByParent, R.covNoParent, R.hasCam);
    int hasCam = 1 + bestL + bestR;

    int lSafe = min2(L.covNoParent, L.hasCam);
    int rSafe = min2(R.covNoParent, R.hasCam);
    int covByParent = lSafe + rSafe;
    int covNoParent = min2(L.hasCam + rSafe, R.hasCam + lSafe);

    return {covByParent, covNoParent, hasCam};
}

// Approach 1: Bottom-Up 3-State Tree DP — O(n) time, O(h) space
int minCameraCoverDP(TreeArena &t, int root) {
    if (root == -1) return 0;
    CamDP res = solveCamDP(t, root);
    return min2(res.covNoParent, res.hasCam);
}

// States: 0 = NEEDS_COVER, 1 = HAS_CAMERA, 2 = COVERED
int cameraGreedyDFS(TreeArena &t, int u, int &cameras) {
    if (u == -1) return 2;
    int L = cameraGreedyDFS(t, t.left[u], cameras);
    int R = cameraGreedyDFS(t, t.right[u], cameras);
    if (L == 0 || R == 0) {
        cameras++;
        return 1;
    }
    if (L == 1 || R == 1) return 2;
    return 0;
}

// Approach 2 (Fastest Optimal): Greedy Bottom-Up 3-State Postorder — O(n) time, O(h) space
int minCameraCoverGreedy(TreeArena &t, int root) {
    int cameras = 0;
    if (cameraGreedyDFS(t, root, cameras) == 0) cameras++;
    return cameras;
}

int main() {
    TreeArena emptyTree;
    assert(minCameraCoverDP(emptyTree, -1) == 0);
    assert(minCameraCoverGreedy(emptyTree, -1) == 0);

    TreeArena single;
    int s0 = single.newNode(0);
    assert(minCameraCoverDP(single, s0) == 1);
    assert(minCameraCoverGreedy(single, s0) == 1);

    TreeArena t1;
    int a0 = t1.newNode(0);
    int a1 = t1.newNode(0);
    int a2 = t1.newNode(0);
    int a3 = t1.newNode(0);
    t1.left[a0] = a1;
    t1.left[a1] = a2;
    t1.right[a1] = a3;
    assert(minCameraCoverDP(t1, a0) == 1);
    assert(minCameraCoverGreedy(t1, a0) == 1);

    TreeArena t2;
    int b0 = t2.newNode(0);
    int b1 = t2.newNode(0);
    int b2 = t2.newNode(0);
    int b3 = t2.newNode(0);
    int b4 = t2.newNode(0);
    t2.left[b0] = b1;
    t2.left[b1] = b2;
    t2.left[b2] = b3;
    t2.right[b3] = b4;
    assert(minCameraCoverDP(t2, b0) == 2);
    assert(minCameraCoverGreedy(t2, b0) == 2);

    cout << "LC #968 Binary Tree Cameras: DP & Greedy passed\n";
    return 0;
}
