#include <cassert>
#include <iostream>

using namespace std;

#define MAX_NODES 512
#define HASH_CAP 2048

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

struct RawHashTable {
    long long keys[HASH_CAP];
    int counts[HASH_CAP];
    bool used[HASH_CAP];

    void init() {
        for (int i = 0; i < HASH_CAP; i++) {
            keys[i] = 0;
            counts[i] = 0;
            used[i] = false;
        }
    }

    int hashKey(long long k) {
        unsigned long long x = (unsigned long long)k;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        x ^= (x >> 31);
        return (int)(x & (HASH_CAP - 1));
    }

    int get(long long k) {
        int idx = hashKey(k);
        while (used[idx]) {
            if (keys[idx] == k) return counts[idx];
            idx = (idx + 1) & (HASH_CAP - 1);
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
            idx = (idx + 1) & (HASH_CAP - 1);
        }
        used[idx] = true;
        keys[idx] = k;
        counts[idx] = delta;
    }
};

int countFromNode(RawTree &t, int u, long long rem) {
    if (u == -1) return 0;
    int hit = (t.val[u] == rem) ? 1 : 0;
    return hit + countFromNode(t, t.left[u], rem - t.val[u]) +
                 countFromNode(t, t.right[u], rem - t.val[u]);
}

int pathSumNested(RawTree &t, int u, long long targetSum) {
    if (u == -1) return 0;
    return countFromNode(t, u, targetSum) +
           pathSumNested(t, t.left[u], targetSum) +
           pathSumNested(t, t.right[u], targetSum);
}

int prefixDFS(RawTree &t, int u, long long currSum, long long target, RawHashTable &table) {
    if (u == -1) return 0;
    currSum += t.val[u];
    int total = table.get(currSum - target);
    table.add(currSum, 1);
    total += prefixDFS(t, t.left[u], currSum, target, table);
    total += prefixDFS(t, t.right[u], currSum, target, table);
    table.add(currSum, -1);
    return total;
}

int pathSumPrefix(RawTree &t, int root, long long targetSum) {
    RawHashTable table;
    table.init();
    table.add(0, 1);
    return prefixDFS(t, root, 0, targetSum, table);
}

int main() {
    RawTree t;
    t.init();
    int n10 = t.newNode(10);
    int n5 = t.newNode(5);
    int nM3 = t.newNode(-3);
    int n3a = t.newNode(3);
    int n2 = t.newNode(2);
    t.left[n10] = n5; t.right[n10] = nM3;
    t.left[n5] = n3a; t.right[n5] = n2;
    t.right[nM3] = t.newNode(11);
    t.left[n3a] = t.newNode(3);
    t.right[n3a] = t.newNode(-2);
    t.right[n2] = t.newNode(1);

    assert(pathSumNested(t, n10, 8) == 3);
    assert(pathSumPrefix(t, n10, 8) == 3);
    assert(pathSumPrefix(t, -1, 0) == 0);

    cout << "LC #437 Path Sum III (raw array): passed\n";
    return 0;
}
