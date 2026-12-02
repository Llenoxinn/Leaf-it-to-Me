#include <cassert>
#include <iostream>

using namespace std;

#define MAX_NODES 256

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

struct Entry {
    int col;
    int row;
    int val;
};

struct BFSState {
    int u;
    int row;
    int col;
};

struct RawBFSQueue {
    BFSState data[MAX_NODES];
    int head;
    int tail;
    int sz;

    void init() {
        head = 0;
        tail = 0;
        sz = 0;
    }

    bool empty() { return sz == 0; }

    void push(int u, int r, int c) {
        data[tail] = {u, r, c};
        tail = (tail + 1) % MAX_NODES;
        sz++;
    }

    BFSState pop() {
        BFSState x = data[head];
        head = (head + 1) % MAX_NODES;
        sz--;
        return x;
    }
};

bool entryLess(Entry a, Entry b) {
    if (a.col != b.col) return a.col < b.col;
    if (a.row != b.row) return a.row < b.row;
    return a.val < b.val;
}

void mergeSortEntries(Entry arr[], Entry tmp[], int l, int r) {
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

void collectDFS(RawTree &t, int u, int row, int col, Entry entries[], int &len) {
    if (u == -1) return;
    entries[len++] = {col, row, t.val[u]};
    collectDFS(t, t.left[u], row + 1, col - 1, entries, len);
    collectDFS(t, t.right[u], row + 1, col + 1, entries, len);
}

struct ColResult {
    int colCount;
    int colLen[MAX_NODES];
    int colVals[MAX_NODES][64];

    void init() {
        colCount = 0;
        for (int i = 0; i < MAX_NODES; i++) colLen[i] = 0;
    }
};

void verticalDFSSort(RawTree &t, int root, ColResult &res) {
    res.init();
    if (root == -1) return;
    Entry entries[MAX_NODES], tmp[MAX_NODES];
    int len = 0;
    collectDFS(t, root, 0, 0, entries, len);
    mergeSortEntries(entries, tmp, 0, len - 1);

    for (int i = 0; i < len; i++) {
        if (i == 0 || entries[i].col != entries[i - 1].col) {
            res.colCount++;
        }
        int c = res.colCount - 1;
        res.colVals[c][res.colLen[c]++] = entries[i].val;
    }
}

void verticalBFS(RawTree &t, int root, ColResult &res) {
    res.init();
    if (root == -1) return;
    Entry entries[MAX_NODES], tmp[MAX_NODES];
    int len = 0;
    RawBFSQueue q;
    q.init();
    q.push(root, 0, 0);
    while (!q.empty()) {
        BFSState cur = q.pop();
        entries[len++] = {cur.col, cur.row, t.val[cur.u]};
        if (t.left[cur.u] != -1) q.push(t.left[cur.u], cur.row + 1, cur.col - 1);
        if (t.right[cur.u] != -1) q.push(t.right[cur.u], cur.row + 1, cur.col + 1);
    }
    mergeSortEntries(entries, tmp, 0, len - 1);
    for (int i = 0; i < len; i++) {
        if (i == 0 || entries[i].col != entries[i - 1].col) {
            res.colCount++;
        }
        int c = res.colCount - 1;
        res.colVals[c][res.colLen[c]++] = entries[i].val;
    }
}

int main() {
    RawTree t;
    t.init();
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

    ColResult rDfs, rBfs;
    verticalDFSSort(t, n1, rDfs);
    verticalBFS(t, n1, rBfs);

    assert(rDfs.colCount == 5 && rBfs.colCount == 5);
    assert(rDfs.colLen[0] == 1 && rDfs.colVals[0][0] == 4);
    assert(rDfs.colLen[1] == 1 && rDfs.colVals[1][0] == 2);
    assert(rDfs.colLen[2] == 3 && rDfs.colVals[2][0] == 1 &&
           rDfs.colVals[2][1] == 5 && rDfs.colVals[2][2] == 6);
    assert(rDfs.colLen[3] == 1 && rDfs.colVals[3][0] == 3);
    assert(rDfs.colLen[4] == 1 && rDfs.colVals[4][0] == 7);

    for (int c = 0; c < 5; c++) {
        assert(rBfs.colLen[c] == rDfs.colLen[c]);
        for (int j = 0; j < rDfs.colLen[c]; j++) {
            assert(rBfs.colVals[c][j] == rDfs.colVals[c][j]);
        }
    }

    cout << "LC #987 Vertical Order Traversal (raw array): passed\n";
    return 0;
}
