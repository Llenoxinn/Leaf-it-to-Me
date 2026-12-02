#include <cassert>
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

struct MirrorPair {
    int a;
    int b;
};

struct RawMirrorQueue {
    MirrorPair data[MAX_NODES * 2];
    int head;
    int tail;
    int sz;

    void init() {
        head = 0;
        tail = 0;
        sz = 0;
    }

    bool empty() { return sz == 0; }

    void push(int a, int b) {
        data[tail] = {a, b};
        tail = (tail + 1) % (MAX_NODES * 2);
        sz++;
    }

    MirrorPair pop() {
        MirrorPair x = data[head];
        head = (head + 1) % (MAX_NODES * 2);
        sz--;
        return x;
    }
};

bool isMirrorDFS(RawTree &t, int a, int b) {
    if (a == -1 && b == -1) return true;
    if (a == -1 || b == -1) return false;
    if (t.val[a] != t.val[b]) return false;
    return isMirrorDFS(t, t.left[a], t.right[b]) &&
           isMirrorDFS(t, t.right[a], t.left[b]);
}

bool isSymmetricDFS(RawTree &t, int root) {
    if (root == -1) return true;
    return isMirrorDFS(t, t.left[root], t.right[root]);
}

bool isSymmetricBFS(RawTree &t, int root) {
    if (root == -1) return true;
    RawMirrorQueue q;
    q.init();
    q.push(t.left[root], t.right[root]);
    while (!q.empty()) {
        MirrorPair cur = q.pop();
        if (cur.a == -1 && cur.b == -1) continue;
        if (cur.a == -1 || cur.b == -1) return false;
        if (t.val[cur.a] != t.val[cur.b]) return false;
        q.push(t.left[cur.a], t.right[cur.b]);
        q.push(t.right[cur.a], t.left[cur.b]);
    }
    return true;
}

int main() {
    RawTree sym;
    sym.init();
    int s1 = sym.newNode(1);
    int s2l = sym.newNode(2);
    int s2r = sym.newNode(2);
    sym.left[s1] = s2l;
    sym.right[s1] = s2r;
    sym.left[s2l] = sym.newNode(3);
    sym.right[s2l] = sym.newNode(4);
    sym.left[s2r] = sym.newNode(4);
    sym.right[s2r] = sym.newNode(3);
    assert(isSymmetricDFS(sym, s1));
    assert(isSymmetricBFS(sym, s1));

    RawTree asym;
    asym.init();
    int a1 = asym.newNode(1);
    int a2l = asym.newNode(2);
    int a2r = asym.newNode(2);
    asym.left[a1] = a2l;
    asym.right[a1] = a2r;
    asym.right[a2l] = asym.newNode(3);
    asym.right[a2r] = asym.newNode(3);
    assert(!isSymmetricDFS(asym, a1));
    assert(!isSymmetricBFS(asym, a1));

    cout << "LC #101 Symmetric Tree (raw array): passed\n";
    return 0;
}
