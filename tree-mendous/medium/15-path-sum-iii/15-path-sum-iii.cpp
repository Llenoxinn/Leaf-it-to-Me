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

int countFromNode(TreeArena &t, int u, long long rem) {
    if (u == -1) return 0;
    int hit = (t.val[u] == rem) ? 1 : 0;
    return hit + countFromNode(t, t.left[u], rem - t.val[u]) +
                 countFromNode(t, t.right[u], rem - t.val[u]);
}

// Approach 1: Nested DFS From Every Node — O(n^2) worst-case time, O(h) space
int pathSumNested(TreeArena &t, int u, long long targetSum) {
    if (u == -1) return 0;
    return countFromNode(t, u, targetSum) +
           pathSumNested(t, t.left[u], targetSum) +
           pathSumNested(t, t.right[u], targetSum);
}

// Custom open-addressing hash map (replaces banned unordered_map)
struct PrefixHashTable {
    vector<long long> keys;
    vector<int> counts;
    vector<bool> used;
    int mask;

    void init(int minSlots) {
        int cap = 16;
        while (cap < minSlots * 2) cap *= 2;
        keys.assign(cap, 0);
        counts.assign(cap, 0);
        used.assign(cap, false);
        mask = cap - 1;
    }

    int hashKey(long long k) {
        unsigned long long x = (unsigned long long)k;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        x ^= (x >> 31);
        return (int)(x & (unsigned long long)mask);
    }

    int get(long long k) {
        int idx = hashKey(k);
        while (used[idx]) {
            if (keys[idx] == k) return counts[idx];
            idx = (idx + 1) & mask;
        }
        return 0;
    }

    void add(long long k, int delta) {
        int idx = hashKey(k);
        while (used[idx]) {
            if (keys[idx] == k) {
                counts[idx] += delta;
                return;
            }
            idx = (idx + 1) & mask;
        }
        used[idx] = true;
        keys[idx] = k;
        counts[idx] = delta;
    }
};

int prefixDFS(TreeArena &t, int u, long long currSum, long long target, PrefixHashTable &table) {
    if (u == -1) return 0;
    currSum += t.val[u];
    int total = table.get(currSum - target);
    table.add(currSum, 1);
    total += prefixDFS(t, t.left[u], currSum, target, table);
    total += prefixDFS(t, t.right[u], currSum, target, table);
    table.add(currSum, -1);
    return total;
}

// Approach 2 (Fastest Optimal, Zero unordered_map): Prefix Sum Backtracking DFS — O(n) time
int pathSumPrefix(TreeArena &t, int root, long long targetSum) {
    PrefixHashTable table;
    table.init((int)t.val.size() + 8);
    table.add(0, 1);
    return prefixDFS(t, root, 0, targetSum, table);
}

int main() {
    TreeArena t;
    int n10 = t.newNode(10);
    int n5 = t.newNode(5);
    int nM3 = t.newNode(-3);
    int n3a = t.newNode(3);
    int n2 = t.newNode(2);
    int n11 = t.newNode(11);
    int n3b = t.newNode(3);
    int nM2 = t.newNode(-2);
    int n1 = t.newNode(1);
    t.left[n10] = n5; t.right[n10] = nM3;
    t.left[n5] = n3a; t.right[n5] = n2;
    t.right[nM3] = n11;
    t.left[n3a] = n3b; t.right[n3a] = nM2;
    t.right[n2] = n1;

    assert(pathSumNested(t, n10, 8) == 3);
    assert(pathSumPrefix(t, n10, 8) == 3);

    // 32-bit overflow test
    TreeArena big;
    int b1 = big.newNode(1000000000);
    int b2 = big.newNode(1000000000);
    int b3 = big.newNode(294967296);
    int b4 = big.newNode(1000000000);
    int b5 = big.newNode(1000000000);
    big.left[b1] = b2;
    big.left[b2] = b3;
    big.left[b3] = b4;
    big.left[b4] = b5;
    assert(pathSumNested(big, b1, 0) == 0);
    assert(pathSumPrefix(big, b1, 0) == 0);

    // Target 0 with zero-value nodes
    TreeArena z;
    int z1 = z.newNode(0);
    int z2 = z.newNode(1);
    int z3 = z.newNode(-1);
    z.left[z1] = z2;
    z.left[z2] = z3;
    assert(pathSumNested(z, z1, 0) == 3); // [0], [1,-1], [0,1,-1]
    assert(pathSumPrefix(z, z1, 0) == 3);

    cout << "LC #437 Path Sum III: Nested & PrefixHash passed\n";
    return 0;
}
