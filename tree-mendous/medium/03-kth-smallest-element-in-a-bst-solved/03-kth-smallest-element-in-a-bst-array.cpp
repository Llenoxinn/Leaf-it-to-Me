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

int kthSmallestStack(RawTree &t, int root, int k) {
    int st[MAX_NODES];
    int top = 0;
    int curr = root;
    while (curr != -1 || top > 0) {
        while (curr != -1) {
            st[top++] = curr;
            curr = t.left[curr];
        }
        curr = st[--top];
        k--;
        if (k == 0) return t.val[curr];
        curr = t.right[curr];
    }
    return -1;
}

int kthSmallestMorris(RawTree &t, int root, int k) {
    int curr = root;
    int rem = k;
    int ans = -1;

    while (curr != -1) {
        if (t.left[curr] == -1) {
            rem--;
            if (rem == 0) ans = t.val[curr];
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
                rem--;
                if (rem == 0) ans = t.val[curr];
                curr = t.right[curr];
            }
        }
    }
    return ans;
}

int main() {
    RawTree t;
    t.init();
    int n5 = t.newNode(5);
    int n3 = t.newNode(3);
    int n6 = t.newNode(6);
    int n2 = t.newNode(2);
    int n4 = t.newNode(4);
    int n1 = t.newNode(1);
    t.left[n5] = n3;
    t.right[n5] = n6;
    t.left[n3] = n2;
    t.right[n3] = n4;
    t.left[n2] = n1;

    for (int k = 1; k <= 6; k++) {
        assert(kthSmallestStack(t, n5, k) == k);
        assert(kthSmallestMorris(t, n5, k) == k);
    }
    assert(t.right[n1] == -1 && t.right[n4] == -1);

    cout << "LC #230 Kth Smallest in a BST (raw array): passed\n";
    return 0;
}
