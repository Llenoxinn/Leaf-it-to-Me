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

struct Entry {
    int col;
    int row;
    int val;
};

bool entryLess(Entry a, Entry b) {
    if (a.col != b.col) return a.col < b.col;
    if (a.row != b.row) return a.row < b.row;
    return a.val < b.val;
}

void mergeSortEntries(vector<Entry> &arr, vector<Entry> &tmp, int l, int r) {
    if (l >= r) return;
    int mid = l + (r - l) / 2;
    mergeSortEntries(arr, tmp, l, mid);
    mergeSortEntries(arr, tmp, mid + 1, r);
    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (entryLess(arr[i], arr[j])) tmp[k++] = arr[i++];
        else tmp[k++] = arr[j++];
    }
    while (i <= mid) tmp[k++] = arr[i++];
    while (j <= r) tmp[k++] = arr[j++];
    for (int p = l; p <= r; p++) arr[p] = tmp[p];
}

void collectCoordsDFS(TreeArena &t, int u, int row, int col, vector<Entry> &entries) {
    if (u == -1) return;
    entries.push_back({col, row, t.val[u]});
    collectCoordsDFS(t, t.left[u], row + 1, col - 1, entries);
    collectCoordsDFS(t, t.right[u], row + 1, col + 1, entries);
}

// Approach 1: DFS Coordinate Collection + Merge Sort — O(n log n) time, O(n) space
vector<vector<int>> verticalTraversalDFSSort(TreeArena &t, int root) {
    vector<Entry> entries;
    collectCoordsDFS(t, root, 0, 0, entries);
    if (!entries.empty()) {
        vector<Entry> tmp(entries.size());
        mergeSortEntries(entries, tmp, 0, (int)entries.size() - 1);
    }

    vector<vector<int>> result;
    for (int i = 0; i < (int)entries.size(); i++) {
        if (i == 0 || entries[i].col != entries[i - 1].col) {
            result.push_back(vector<int>());
        }
        result.back().push_back(entries[i].val);
    }
    return result;
}

struct BFSState {
    int u;
    int row;
    int col;
};

// Approach 2: BFS Min/Max-Col Bucketed Sort (Zero map/set) — groups by col & sorts ties per bucket
vector<vector<int>> verticalTraversalBFSBuckets(TreeArena &t, int root) {
    vector<vector<int>> result;
    if (root == -1) return result;

    vector<Entry> nodes;
    int minCol = 0, maxCol = 0;
    queue<BFSState> q;
    q.push({root, 0, 0});
    while (!q.empty()) {
        BFSState cur = q.front();
        q.pop();
        if (cur.col < minCol) minCol = cur.col;
        if (cur.col > maxCol) maxCol = cur.col;
        nodes.push_back({cur.col, cur.row, t.val[cur.u]});
        if (t.left[cur.u] != -1) q.push({t.left[cur.u], cur.row + 1, cur.col - 1});
        if (t.right[cur.u] != -1) q.push({t.right[cur.u], cur.row + 1, cur.col + 1});
    }

    int numCols = maxCol - minCol + 1;
    vector<vector<Entry>> buckets(numCols);
    for (int i = 0; i < (int)nodes.size(); i++) {
        buckets[nodes[i].col - minCol].push_back(nodes[i]);
    }

    result.resize(numCols);
    for (int c = 0; c < numCols; c++) {
        // BFS guarantees non-decreasing row; only sort contiguous ties of identical row
        vector<Entry> &b = buckets[c];
        int i = 0;
        while (i < (int)b.size()) {
            int j = i;
            while (j < (int)b.size() && b[j].row == b[i].row) j++;
            if (j - i > 1) {
                vector<Entry> tmp(b.size());
                mergeSortEntries(b, tmp, i, j - 1);
            }
            for (int k = i; k < j; k++) result[c].push_back(b[k].val);
            i = j;
        }
    }
    return result;
}

int main() {
    TreeArena emptyTree;
    assert(verticalTraversalDFSSort(emptyTree, -1).empty());
    assert(verticalTraversalBFSBuckets(emptyTree, -1).empty());

    TreeArena t;
    int n1 = t.newNode(1);
    int n2 = t.newNode(2);
    int n3 = t.newNode(3);
    int n4 = t.newNode(4);
    int n6 = t.newNode(6);
    int n5 = t.newNode(5);
    int n7 = t.newNode(7);
    t.left[n1] = n2; t.right[n1] = n3;
    t.left[n2] = n4; t.right[n2] = n6;
    t.left[n3] = n5; t.right[n3] = n7;

    vector<vector<int>> expected = {{4}, {2}, {1, 5, 6}, {3}, {7}};
    assert(verticalTraversalDFSSort(t, n1) == expected);
    assert(verticalTraversalBFSBuckets(t, n1) == expected);

    cout << "LC #987 Vertical Order Traversal: DFS Sort & BFS Buckets passed\n";
    return 0;
}
