#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

#define MOD 1000000007LL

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

vector<vector<long long>> buildPascal(int n) {
    vector<vector<long long>> comb(n + 1, vector<long long>(n + 1, 0));
    for (int i = 0; i <= n; i++) {
        comb[i][0] = 1;
        comb[i][i] = 1;
        for (int j = 1; j < i; j++) {
            comb[i][j] = (comb[i - 1][j - 1] + comb[i - 1][j]) % MOD;
        }
    }
    return comb;
}

long long countPartitionDFS(vector<int> &nums, vector<vector<long long>> &comb) {
    int m = (int)nums.size();
    if (m <= 2) return 1;
    vector<int> leftSub, rightSub;
    for (int i = 1; i < m; i++) {
        if (nums[i] < nums[0]) leftSub.push_back(nums[i]);
        else rightSub.push_back(nums[i]);
    }
    long long wL = countPartitionDFS(leftSub, comb);
    long long wR = countPartitionDFS(rightSub, comb);
    long long ways = comb[m - 1][(int)leftSub.size()];
    ways = (ways * wL) % MOD;
    ways = (ways * wR) % MOD;
    return ways;
}

// Approach 1: Recursive Sub-Array Partitioning + Pascal's Triangle — O(n^2) time & space
int numOfWaysPartition(vector<int> &nums) {
    int n = (int)nums.size();
    vector<vector<long long>> comb = buildPascal(n);
    long long total = countPartitionDFS(nums, comb);
    return (int)((total - 1 + MOD) % MOD);
}

int insertBST(TreeArena &t, int root, int v) {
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

BSTCount countTreeDP(TreeArena &t, int u, vector<vector<long long>> &comb) {
    if (u == -1) return {0, 1};
    BSTCount L = countTreeDP(t, t.left[u], comb);
    BSTCount R = countTreeDP(t, t.right[u], comb);
    long long ways = comb[L.sz + R.sz][L.sz];
    ways = (ways * L.ways) % MOD;
    ways = (ways * R.ways) % MOD;
    return {1 + L.sz + R.sz, ways};
}

// Approach 2: Build BST + Bottom-Up Postorder Subtree-Size Combinatorics — zero sub-array copies
int numOfWaysTreeDP(vector<int> &nums) {
    int n = (int)nums.size();
    if (n <= 2) return 0;
    TreeArena t;
    int root = -1;
    for (int i = 0; i < n; i++) root = insertBST(t, root, nums[i]);
    vector<vector<long long>> comb = buildPascal(n);
    BSTCount res = countTreeDP(t, root, comb);
    return (int)((res.ways - 1 + MOD) % MOD);
}

int main() {
    vector<int> a1 = {2, 1, 3};
    assert(numOfWaysPartition(a1) == 1);
    assert(numOfWaysTreeDP(a1) == 1);

    vector<int> a2 = {3, 4, 5, 1, 2};
    assert(numOfWaysPartition(a2) == 5);
    assert(numOfWaysTreeDP(a2) == 5);

    vector<int> a3 = {1, 2, 3};
    assert(numOfWaysPartition(a3) == 0);
    assert(numOfWaysTreeDP(a3) == 0);

    // Larger test with both subtrees having multiple ways
    vector<int> a4 = {4, 2, 1, 3, 6, 5, 7};
    // Complete BST of 7: C(6,3) * C(2,1) * C(2,1) - 1 = 20 * 2 * 2 - 1 = 79
    assert(numOfWaysPartition(a4) == 79);
    assert(numOfWaysTreeDP(a4) == 79);

    cout << "LC #1569 Ways to Reorder Array for Same BST: Partition & TreeDP passed\n";
    return 0;
}
