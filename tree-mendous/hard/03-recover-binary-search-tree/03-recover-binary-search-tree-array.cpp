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

void findSwappedDFS(RawTree &t, int curr, int &prev, int &first, int &second) {
    if (curr == -1) return;
    findSwappedDFS(t, t.left[curr], prev, first, second);
    if (prev != -1 && t.val[prev] > t.val[curr]) {
        if (first == -1) first = prev;
        second = curr;
    }
    prev = curr;
    findSwappedDFS(t, t.right[curr], prev, first, second);
}

void recoverTreeDFS(RawTree &t, int root) {
    int prev = -1, first = -1, second = -1;
    findSwappedDFS(t, root, prev, first, second);
    if (first != -1 && second != -1) {
        int tmp = t.val[first];
        t.val[first] = t.val[second];
        t.val[second] = tmp;
    }
}

void recoverTreeMorris(RawTree &t, int root) {
    int curr = root;
    int prev = -1;
    int first = -1;
    int second = -1;

    while (curr != -1) {
        if (t.left[curr] == -1) {
            if (prev != -1 && t.val[prev] > t.val[curr]) {
                if (first == -1) first = prev;
                second = curr;
            }
            prev = curr;
            curr = t.right[curr];
        } else {
            int pred = t.left[curr];
            while (t.right[pred] != -1 && t.right[pred] != curr) {
                pred = t.right[pred];
            }
            if (t.right[pred] == -1) {
                t.right[pred] = curr;
                curr = t.left[curr];
            } else {
                t.right[pred] = -1;
                if (prev != -1 && t.val[prev] > t.val[curr]) {
                    if (first == -1) first = prev;
                    second = curr;
                }
                prev = curr;
                curr = t.right[curr];
            }
        }
    }

    if (first != -1 && second != -1) {
        int tmp = t.val[first];
        t.val[first] = t.val[second];
        t.val[second] = tmp;
    }
}

void inOrder(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    inOrder(t, t.left[u], out, len);
    out[len++] = t.val[u];
    inOrder(t, t.right[u], out, len);
}

int main() {
    RawTree d1, m1;
    d1.init();
    m1.init();

    int dn3 = d1.newNode(3), dn1 = d1.newNode(1), dn4 = d1.newNode(4), dn2 = d1.newNode(2);
    d1.left[dn3] = dn1; d1.right[dn3] = dn4; d1.left[dn4] = dn2;
    recoverTreeDFS(d1, dn3);

    int mn3 = m1.newNode(3), mn1 = m1.newNode(1), mn4 = m1.newNode(4), mn2 = m1.newNode(2);
    m1.left[mn3] = mn1; m1.right[mn3] = mn4; m1.left[mn4] = mn2;
    recoverTreeMorris(m1, mn3);

    int o1[16], o2[16];
    int l1 = 0, l2 = 0;
    inOrder(d1, dn3, o1, l1);
    inOrder(m1, mn3, o2, l2);
    assert(l1 == 4 && l2 == 4);
    for (int i = 0; i < 4; i++) {
        assert(o1[i] == i + 1);
        assert(o2[i] == i + 1);
    }

    cout << "LC #99 Recover Binary Search Tree (raw array): passed\n";
    return 0;
}
