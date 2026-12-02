#include <cassert>
#include <climits>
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

bool isValidBST(TreeArena &t, int u, long long lo, long long hi) {
    if (u == -1) return true;
    if (t.val[u] <= lo || t.val[u] >= hi) return false;
    return isValidBST(t, t.left[u], lo, t.val[u]) &&
           isValidBST(t, t.right[u], t.val[u], hi);
}

void linearMergeDFS(TreeArena &t, int u, vector<int> &roots,
                    vector<bool> &used, int &mergedCount) {
    if (u == -1) return;
    if (t.left[u] == -1 && t.right[u] == -1) {
        for (int i = 0; i < (int)roots.size(); i++) {
            if (!used[i] && t.val[roots[i]] == t.val[u]) {
                used[i] = true;
                mergedCount++;
                t.left[u] = t.left[roots[i]];
                t.right[u] = t.right[roots[i]];
                break;
            }
        }
    }
    linearMergeDFS(t, t.left[u], roots, used, mergedCount);
    linearMergeDFS(t, t.right[u], roots, used, mergedCount);
}

// Approach 1: Naive Repeated Root-Scan Merge — O(n^2) time, O(n) space
int canMergeLinear(TreeArena &t, vector<int> &roots) {
    int m = (int)roots.size();
    if (m == 0) return -1;

    int mainIdx = -1;
    int candidateCount = 0;
    for (int i = 0; i < m; i++) {
        int rv = t.val[roots[i]];
        bool isLeafAnywhere = false;
        for (int j = 0; j < m; j++) {
            int r = roots[j];
            if ((t.left[r] != -1 && t.val[t.left[r]] == rv) ||
                (t.right[r] != -1 && t.val[t.right[r]] == rv)) {
                isLeafAnywhere = true;
                break;
            }
        }
        if (!isLeafAnywhere) {
            mainIdx = i;
            candidateCount++;
        }
    }
    if (candidateCount != 1) return -1;

    vector<bool> used(m, false);
    used[mainIdx] = true;
    int mergedCount = 1;
    linearMergeDFS(t, roots[mainIdx], roots, used, mergedCount);

    if (mergedCount != m) return -1;
    if (!isValidBST(t, roots[mainIdx], LLONG_MIN, LLONG_MAX)) return -1;
    return roots[mainIdx];
}

// Custom open-addressing hash table (zero unordered_map)
struct IntRootMap {
    vector<int> keys;
    vector<int> rootNode;
    vector<bool> used;
    vector<bool> occupied;
    int mask;

    void init(int minSlots) {
        int cap = 16;
        while (cap < minSlots * 2) cap *= 2;
        keys.assign(cap, 0);
        rootNode.assign(cap, -1);
        used.assign(cap, false);
        occupied.assign(cap, false);
        mask = cap - 1;
    }

    int hashKey(int k) {
        unsigned int x = (unsigned int)k;
        x = ((x >> 16) ^ x) * 0x45d9f3bU;
        x = ((x >> 16) ^ x) * 0x45d9f3bU;
        x = (x >> 16) ^ x;
        return (int)(x & (unsigned int)mask);
    }

    void put(int k, int nodeIdx) {
        int idx = hashKey(k);
        while (occupied[idx]) {
            if (keys[idx] == k) {
                rootNode[idx] = nodeIdx;
                return;
            }
            idx = (idx + 1) & mask;
        }
        occupied[idx] = true;
        keys[idx] = k;
        rootNode[idx] = nodeIdx;
        used[idx] = false;
    }

    int findSlot(int k) {
        int idx = hashKey(k);
        while (occupied[idx]) {
            if (keys[idx] == k) return idx;
            idx = (idx + 1) & mask;
        }
        return -1;
    }
};

bool mergeBoundedDFS(TreeArena &t, int u, long long lo, long long hi,
                     IntRootMap &rootMap, int &mergedCount) {
    if (u == -1) return true;
    if (t.val[u] <= lo || t.val[u] >= hi) return false;

    if (t.left[u] == -1 && t.right[u] == -1) {
        int slot = rootMap.findSlot(t.val[u]);
        if (slot != -1 && !rootMap.used[slot]) {
            rootMap.used[slot] = true;
            mergedCount++;
            int sub = rootMap.rootNode[slot];
            t.left[u] = t.left[sub];
            t.right[u] = t.right[sub];
        }
    }

    return mergeBoundedDFS(t, t.left[u], lo, t.val[u], rootMap, mergedCount) &&
           mergeBoundedDFS(t, t.right[u], t.val[u], hi, rootMap, mergedCount);
}

// Approach 2 (Fastest Optimal, Zero unordered_map): Hash + Single-Pass (lo, hi) Merge DFS — O(n)
int canMergeHash(TreeArena &t, vector<int> &roots) {
    int m = (int)roots.size();
    if (m == 0) return -1;

    IntRootMap rootMap, leafSet;
    rootMap.init(m + 4);
    leafSet.init(m * 2 + 4);

    for (int i = 0; i < m; i++) {
        int r = roots[i];
        rootMap.put(t.val[r], r);
        if (t.left[r] != -1) leafSet.put(t.val[t.left[r]], 1);
        if (t.right[r] != -1) leafSet.put(t.val[t.right[r]], 1);
    }

    int mainRoot = -1;
    int candCount = 0;
    for (int i = 0; i < m; i++) {
        int r = roots[i];
        if (leafSet.findSlot(t.val[r]) == -1) {
            mainRoot = r;
            candCount++;
        }
    }
    if (candCount != 1) return -1;

    int mainSlot = rootMap.findSlot(t.val[mainRoot]);
    rootMap.used[mainSlot] = true;
    int mergedCount = 1;

    if (!mergeBoundedDFS(t, mainRoot, LLONG_MIN, LLONG_MAX, rootMap, mergedCount)) {
        return -1;
    }
    return (mergedCount == m) ? mainRoot : -1;
}

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

int buildValidCase(TreeArena &t, vector<int> &roots) {
    // [2, 1], [3, 2, 5], [5, 4]
    int a = t.newNode(2); t.left[a] = t.newNode(1);
    int b = t.newNode(3); t.left[b] = t.newNode(2); t.right[b] = t.newNode(5);
    int c = t.newNode(5); t.left[c] = t.newNode(4);
    roots = {a, b, c};
    return b;
}

int buildViolationCase(TreeArena &t, vector<int> &roots) {
    // [5, 3, 8], [3, 2, 6] -> 6 violates ancestor 5 bound!
    int a = t.newNode(5); t.left[a] = t.newNode(3); t.right[a] = t.newNode(8);
    int b = t.newNode(3); t.left[b] = t.newNode(2); t.right[b] = t.newNode(6);
    roots = {a, b};
    return a;
}

int buildCycleCase(TreeArena &t, vector<int> &roots) {
    // [2, 1], [3, null, 4], [4, 3, null] -> disconnected 2 + cycle (3, 4)
    int a = t.newNode(2); t.left[a] = t.newNode(1);
    int b = t.newNode(3); t.right[b] = t.newNode(4);
    int c = t.newNode(4); t.left[c] = t.newNode(3);
    roots = {a, b, c};
    return a;
}

int main() {
    TreeArena t1, t2;
    vector<int> r1, r2;
    buildValidCase(t1, r1);
    buildValidCase(t2, r2);
    int res1 = canMergeLinear(t1, r1);
    int res2 = canMergeHash(t2, r2);
    assert(res1 != -1 && res2 != -1);
    vector<int> o1, o2;
    inOrder(t1, res1, o1);
    inOrder(t2, res2, o2);
    vector<int> exp = {1, 2, 3, 4, 5};
    assert(o1 == exp && o2 == exp);

    TreeArena v1, v2;
    vector<int> rv1, rv2;
    buildViolationCase(v1, rv1);
    buildViolationCase(v2, rv2);
    assert(canMergeLinear(v1, rv1) == -1);
    assert(canMergeHash(v2, rv2) == -1);

    TreeArena c1, c2;
    vector<int> rc1, rc2;
    buildCycleCase(c1, rc1);
    buildCycleCase(c2, rc2);
    assert(canMergeLinear(c1, rc1) == -1);
    assert(canMergeHash(c2, rc2) == -1);

    cout << "LC #1932 Merge BSTs to Create Single BST: Linear & Hash passed\n";
    return 0;
}
