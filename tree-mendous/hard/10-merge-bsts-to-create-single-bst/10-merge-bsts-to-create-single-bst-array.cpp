#include <cassert>
#include <climits>
#include <iostream>

using namespace std;

#define MAX_NODES 512
#define HASH_CAP 1024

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

struct RawRootMap {
    int keys[HASH_CAP];
    int rootNode[HASH_CAP];
    bool used[HASH_CAP];
    bool occupied[HASH_CAP];

    void init() {
        for (int i = 0; i < HASH_CAP; i++) {
            keys[i] = 0;
            rootNode[i] = -1;
            used[i] = false;
            occupied[i] = false;
        }
    }

    int hashKey(int k) {
        unsigned int x = (unsigned int)k;
        x = ((x >> 16) ^ x) * 0x45d9f3bU;
        x = ((x >> 16) ^ x) * 0x45d9f3bU;
        x = (x >> 16) ^ x;
        return (int)(x & (HASH_CAP - 1));
    }

    void put(int k, int nodeIdx) {
        int idx = hashKey(k);
        while (occupied[idx]) {
            if (keys[idx] == k) {
                rootNode[idx] = nodeIdx;
                return;
            }
            idx = (idx + 1) & (HASH_CAP - 1);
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
            idx = (idx + 1) & (HASH_CAP - 1);
        }
        return -1;
    }
};

bool isValidBST(RawTree &t, int u, long long lo, long long hi) {
    if (u == -1) return true;
    if (t.val[u] <= lo || t.val[u] >= hi) return false;
    return isValidBST(t, t.left[u], lo, t.val[u]) &&
           isValidBST(t, t.right[u], t.val[u], hi);
}

void linearMergeDFS(RawTree &t, int u, int roots[], int m,
                    bool used[], int &mergedCount) {
    if (u == -1) return;
    if (t.left[u] == -1 && t.right[u] == -1) {
        for (int i = 0; i < m; i++) {
            if (!used[i] && t.val[roots[i]] == t.val[u]) {
                used[i] = true;
                mergedCount++;
                t.left[u] = t.left[roots[i]];
                t.right[u] = t.right[roots[i]];
                break;
            }
        }
    }
    linearMergeDFS(t, t.left[u], roots, m, used, mergedCount);
    linearMergeDFS(t, t.right[u], roots, m, used, mergedCount);
}

int canMergeLinear(RawTree &t, int roots[], int m) {
    if (m == 0) return -1;
    int mainIdx = -1, cand = 0;
    for (int i = 0; i < m; i++) {
        int rv = t.val[roots[i]];
        bool isLeaf = false;
        for (int j = 0; j < m; j++) {
            int r = roots[j];
            if ((t.left[r] != -1 && t.val[t.left[r]] == rv) ||
                (t.right[r] != -1 && t.val[t.right[r]] == rv)) {
                isLeaf = true;
                break;
            }
        }
        if (!isLeaf) {
            mainIdx = i;
            cand++;
        }
    }
    if (cand != 1) return -1;

    bool used[MAX_NODES];
    for (int i = 0; i < m; i++) used[i] = false;
    used[mainIdx] = true;
    int mergedCount = 1;
    linearMergeDFS(t, roots[mainIdx], roots, m, used, mergedCount);
    if (mergedCount != m) return -1;
    if (!isValidBST(t, roots[mainIdx], LLONG_MIN, LLONG_MAX)) return -1;
    return roots[mainIdx];
}

bool mergeBoundedDFS(RawTree &t, int u, long long lo, long long hi,
                     RawRootMap &rootMap, int &mergedCount) {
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

int canMergeHash(RawTree &t, int roots[], int m) {
    if (m == 0) return -1;
    RawRootMap rootMap, leafSet;
    rootMap.init();
    leafSet.init();
    for (int i = 0; i < m; i++) {
        int r = roots[i];
        rootMap.put(t.val[r], r);
        if (t.left[r] != -1) leafSet.put(t.val[t.left[r]], 1);
        if (t.right[r] != -1) leafSet.put(t.val[t.right[r]], 1);
    }
    int mainRoot = -1, cand = 0;
    for (int i = 0; i < m; i++) {
        if (leafSet.findSlot(t.val[roots[i]]) == -1) {
            mainRoot = roots[i];
            cand++;
        }
    }
    if (cand != 1) return -1;
    rootMap.used[rootMap.findSlot(t.val[mainRoot])] = true;
    int mergedCount = 1;
    if (!mergeBoundedDFS(t, mainRoot, LLONG_MIN, LLONG_MAX, rootMap, mergedCount)) return -1;
    return (mergedCount == m) ? mainRoot : -1;
}

void inOrder(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    inOrder(t, t.left[u], out, len);
    out[len++] = t.val[u];
    inOrder(t, t.right[u], out, len);
}

int main() {
    RawTree t1, t2;
    t1.init(); t2.init();
    int r1[3], r2[3];
    r1[0] = t1.newNode(2); t1.left[r1[0]] = t1.newNode(1);
    r1[1] = t1.newNode(3); t1.left[r1[1]] = t1.newNode(2); t1.right[r1[1]] = t1.newNode(5);
    r1[2] = t1.newNode(5); t1.left[r1[2]] = t1.newNode(4);

    r2[0] = t2.newNode(2); t2.left[r2[0]] = t2.newNode(1);
    r2[1] = t2.newNode(3); t2.left[r2[1]] = t2.newNode(2); t2.right[r2[1]] = t2.newNode(5);
    r2[2] = t2.newNode(5); t2.left[r2[2]] = t2.newNode(4);

    int m1 = canMergeLinear(t1, r1, 3);
    int m2 = canMergeHash(t2, r2, 3);
    assert(m1 != -1 && m2 != -1);

    int o1[16], o2[16], l1 = 0, l2 = 0;
    inOrder(t1, m1, o1, l1);
    inOrder(t2, m2, o2, l2);
    assert(l1 == 5 && l2 == 5);
    for (int i = 0; i < 5; i++) assert(o1[i] == i + 1 && o2[i] == i + 1);

    RawTree bad;
    bad.init();
    int rb[2];
    rb[0] = bad.newNode(5); bad.left[rb[0]] = bad.newNode(3); bad.right[rb[0]] = bad.newNode(8);
    rb[1] = bad.newNode(3); bad.left[rb[1]] = bad.newNode(2); bad.right[rb[1]] = bad.newNode(6);
    assert(canMergeHash(bad, rb, 2) == -1);

    cout << "LC #1932 Merge BSTs (raw array): passed\n";
    return 0;
}
