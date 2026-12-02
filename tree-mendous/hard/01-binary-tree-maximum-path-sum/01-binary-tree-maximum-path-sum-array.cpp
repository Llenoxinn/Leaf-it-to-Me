#include <cassert>
#include <climits>
#include <iostream>

using namespace std;

#define MAX_NODES 1024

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

struct PostFrame {
    int u;
    bool ready;
};

int maxGainDFS(RawTree &t, int u, int &best) {
    if (u == -1) return 0;
    int lg = maxGainDFS(t, t.left[u], best);
    if (lg < 0) lg = 0;
    int rg = maxGainDFS(t, t.right[u], best);
    if (rg < 0) rg = 0;
    int through = t.val[u] + lg + rg;
    if (through > best) best = through;
    return t.val[u] + (lg > rg ? lg : rg);
}

int maxPathSumDFS(RawTree &t, int root) {
    int best = INT_MIN;
    maxGainDFS(t, root, best);
    return best;
}

int maxPathSumIterative(RawTree &t, int root) {
    if (root == -1) return 0;
    int gain[MAX_NODES];
    for (int i = 0; i < t.count; i++) gain[i] = 0;
    PostFrame st[MAX_NODES * 2];
    int top = 0;
    st[top++] = {root, false};
    int best = INT_MIN;

    while (top > 0) {
        PostFrame f = st[--top];
        if (f.u == -1) continue;
        if (f.ready) {
            int lg = (t.left[f.u] != -1 && gain[t.left[f.u]] > 0) ? gain[t.left[f.u]] : 0;
            int rg = (t.right[f.u] != -1 && gain[t.right[f.u]] > 0) ? gain[t.right[f.u]] : 0;
            int through = t.val[f.u] + lg + rg;
            if (through > best) best = through;
            gain[f.u] = t.val[f.u] + (lg > rg ? lg : rg);
        } else {
            st[top++] = {f.u, true};
            if (t.right[f.u] != -1) st[top++] = {t.right[f.u], false};
            if (t.left[f.u] != -1) st[top++] = {t.left[f.u], false};
        }
    }
    return best;
}

int main() {
    RawTree t;
    t.init();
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

    RawTree neg;
    neg.init();
    int g3 = neg.newNode(-3);
    assert(maxPathSumDFS(neg, g3) == -3);
    assert(maxPathSumIterative(neg, g3) == -3);

    cout << "LC #124 Binary Tree Maximum Path Sum (raw array): passed\n";
    return 0;
}
