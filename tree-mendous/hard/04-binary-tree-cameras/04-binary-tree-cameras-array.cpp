#include <cassert>
#include <iostream>

using namespace std;

#define MAX_NODES 1024
#define INF_CAM 100000000

struct RawTree {
    int val[MAX_NODES];
    int left[MAX_NODES];
    int right[MAX_NODES];
    int count;

    void init() { count = 0; }

    int newNode(int v) {
        int idx = count++;
        val[idx] = v;
        left[idx] = -1;
        right[idx] = -1;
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

CamDP solveCamDP(RawTree &t, int u) {
    if (u == -1) return {0, 0, INF_CAM};
    CamDP L = solveCamDP(t, t.left[u]);
    CamDP R = solveCamDP(t, t.right[u]);

    int hasCam = 1 + min3(L.covByParent, L.covNoParent, L.hasCam) +
                 min3(R.covByParent, R.covNoParent, R.hasCam);
    int lSafe = min2(L.covNoParent, L.hasCam);
    int rSafe = min2(R.covNoParent, R.hasCam);
    int covByParent = lSafe + rSafe;
    int covNoParent = min2(L.hasCam + rSafe, R.hasCam + lSafe);
    return {covByParent, covNoParent, hasCam};
}

int minCameraCoverDP(RawTree &t, int root) {
    if (root == -1) return 0;
    CamDP res = solveCamDP(t, root);
    return min2(res.covNoParent, res.hasCam);
}

int cameraGreedyDFS(RawTree &t, int u, int &cameras) {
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

int minCameraCoverGreedy(RawTree &t, int root) {
    int cameras = 0;
    if (cameraGreedyDFS(t, root, cameras) == 0) cameras++;
    return cameras;
}

int main() {
    RawTree t1;
    t1.init();
    int a0 = t1.newNode(0), a1 = t1.newNode(0);
    t1.left[a0] = a1;
    t1.left[a1] = t1.newNode(0);
    t1.right[a1] = t1.newNode(0);
    assert(minCameraCoverDP(t1, a0) == 1);
    assert(minCameraCoverGreedy(t1, a0) == 1);

    RawTree t2;
    t2.init();
    int b0 = t2.newNode(0), b1 = t2.newNode(0), b2 = t2.newNode(0), b3 = t2.newNode(0);
    t2.left[b0] = b1;
    t2.left[b1] = b2;
    t2.left[b2] = b3;
    t2.right[b3] = t2.newNode(0);
    assert(minCameraCoverDP(t2, b0) == 2);
    assert(minCameraCoverGreedy(t2, b0) == 2);

    RawTree single;
    single.init();
    int s = single.newNode(0);
    assert(minCameraCoverDP(single, s) == 1);
    assert(minCameraCoverGreedy(single, s) == 1);

    cout << "LC #968 Binary Tree Cameras (raw array): passed\n";
    return 0;
}
