#include <cassert>
#include <iostream>

using namespace std;

#define MAX_N 64
#define MOD 1000000007LL

struct RawTree {
    int val[MAX_N];
    int left[MAX_N];
    int right[MAX_N];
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

struct PascalTable {
    long long c[MAX_N][MAX_N];

    void init(int n) {
        for (int i = 0; i <= n; i++) {
            c[i][0] = 1;
            c[i][i] = 1;
            for (int j = 1; j < i; j++) {
                c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % MOD;
            }
        }
    }
};

long long countPartitionDFS(int nums[], int m, PascalTable &pt) {
    if (m <= 2) return 1;
    int leftSub[MAX_N], rightSub[MAX_N];
    int lLen = 0, rLen = 0;
    for (int i = 1; i < m; i++) {
        if (nums[i] < nums[0]) leftSub[lLen++] = nums[i];
        else rightSub[rLen++] = nums[i];
    }
    long long wL = countPartitionDFS(leftSub, lLen, pt);
    long long wR = countPartitionDFS(rightSub, rLen, pt);
    long long ways = pt.c[m - 1][lLen];
    ways = (ways * wL) % MOD;
    ways = (ways * wR) % MOD;
    return ways;
}

int numOfWaysPartition(int nums[], int n) {
    PascalTable pt;
    pt.init(n);
    long long total = countPartitionDFS(nums, n, pt);
    return (int)((total - 1 + MOD) % MOD);
}

int insertBST(RawTree &t, int root, int v) {
    if (root == -1) return t.newNode(v);
    int curr = root;
    int prev = -1;
    while (curr != -1) {
        prev = curr;
        curr = (v < t.val[curr]) ? t.left[curr] : t.right[curr];
    }
    int node = t.newNode(v);
    if (v < t.val[prev]) t.left[prev] = node;
    else t.right[prev] = node;
    return root;
}

struct BSTCount {
    int sz;
    long long ways;
};

BSTCount countTreeDP(RawTree &t, int u, PascalTable &pt) {
    if (u == -1) return {0, 1};
    BSTCount L = countTreeDP(t, t.left[u], pt);
    BSTCount R = countTreeDP(t, t.right[u], pt);
    long long ways = pt.c[L.sz + R.sz][L.sz];
    ways = (ways * L.ways) % MOD;
    ways = (ways * R.ways) % MOD;
    return {1 + L.sz + R.sz, ways};
}

int numOfWaysTreeDP(int nums[], int n) {
    if (n <= 2) return 0;
    RawTree t;
    t.init();
    int root = -1;
    for (int i = 0; i < n; i++) root = insertBST(t, root, nums[i]);
    PascalTable pt;
    pt.init(n);
    BSTCount res = countTreeDP(t, root, pt);
    return (int)((res.ways - 1 + MOD) % MOD);
}

int main() {
    int a1[3] = {2, 1, 3};
    assert(numOfWaysPartition(a1, 3) == 1);
    assert(numOfWaysTreeDP(a1, 3) == 1);

    int a2[5] = {3, 4, 5, 1, 2};
    assert(numOfWaysPartition(a2, 5) == 5);
    assert(numOfWaysTreeDP(a2, 5) == 5);

    int a4[7] = {4, 2, 1, 3, 6, 5, 7};
    assert(numOfWaysPartition(a4, 7) == 79);
    assert(numOfWaysTreeDP(a4, 7) == 79);

    cout << "LC #1569 Ways to Reorder Array (raw array): passed\n";
    return 0;
}
