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

struct EagerBSTIterator {
    int vals[MAX_NODES];
    int len;
    int pos;

    void fillInorder(RawTree &t, int u) {
        if (u == -1) return;
        fillInorder(t, t.left[u]);
        vals[len++] = t.val[u];
        fillInorder(t, t.right[u]);
    }

    void init(RawTree &t, int root) {
        len = 0;
        pos = 0;
        fillInorder(t, root);
    }

    bool hasNext() { return pos < len; }
    int next() { return vals[pos++]; }
};

struct LazyBSTIterator {
    int st[MAX_NODES];
    int top;

    void pushLeftSpine(RawTree &t, int u) {
        while (u != -1) {
            st[top++] = u;
            u = t.left[u];
        }
    }

    void init(RawTree &t, int root) {
        top = 0;
        pushLeftSpine(t, root);
    }

    bool hasNext() { return top > 0; }

    int next(RawTree &t) {
        int u = st[--top];
        pushLeftSpine(t, t.right[u]);
        return t.val[u];
    }
};

int main() {
    RawTree t;
    t.init();
    int n7 = t.newNode(7);
    int n3 = t.newNode(3);
    int n15 = t.newNode(15);
    t.left[n7] = n3;
    t.right[n7] = n15;
    t.left[n15] = t.newNode(9);
    t.right[n15] = t.newNode(20);

    EagerBSTIterator it1;
    LazyBSTIterator it2;
    it1.init(t, n7);
    it2.init(t, n7);

    int expected[5] = {3, 7, 9, 15, 20};
    for (int i = 0; i < 5; i++) {
        assert(it1.hasNext() && it2.hasNext());
        assert(it1.next() == expected[i]);
        assert(it2.next(t) == expected[i]);
    }
    assert(!it1.hasNext() && !it2.hasNext());

    cout << "LC #173 BST Iterator (raw array): passed\n";
    return 0;
}
