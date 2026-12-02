#include <cassert>
#include <iostream>
#include <stack>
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

// Approach 1: Eager Inorder Flatten Iterator — O(n) init & space, strict O(1) next()
class EagerBSTIterator {
private:
    vector<int> vals;
    int pos;

    void fillInorder(TreeArena &t, int u) {
        if (u == -1) return;
        fillInorder(t, t.left[u]);
        vals.push_back(t.val[u]);
        fillInorder(t, t.right[u]);
    }

public:
    EagerBSTIterator(TreeArena &t, int root) {
        pos = 0;
        fillInorder(t, root);
    }

    bool hasNext() { return pos < (int)vals.size(); }
    int next() { return vals[pos++]; }
};

// Approach 2 (Fastest O(h)-Space): Lazy Left-Spine Stack Iterator — O(1) amortized next()
class LazyBSTIterator {
private:
    stack<int> st;

    void pushLeftSpine(TreeArena &t, int u) {
        while (u != -1) {
            st.push(u);
            u = t.left[u];
        }
    }

public:
    LazyBSTIterator(TreeArena &t, int root) {
        pushLeftSpine(t, root);
    }

    bool hasNext() { return !st.empty(); }

    int next(TreeArena &t) {
        int u = st.top();
        st.pop();
        pushLeftSpine(t, t.right[u]);
        return t.val[u];
    }
};

int main() {
    TreeArena t;
    int n7 = t.newNode(7);
    int n3 = t.newNode(3);
    int n15 = t.newNode(15);
    int n9 = t.newNode(9);
    int n20 = t.newNode(20);
    t.left[n7] = n3;
    t.right[n7] = n15;
    t.left[n15] = n9;
    t.right[n15] = n20;

    EagerBSTIterator it1(t, n7);
    LazyBSTIterator it2(t, n7);

    int expected[5] = {3, 7, 9, 15, 20};
    for (int i = 0; i < 5; i++) {
        assert(it1.hasNext() && it2.hasNext());
        assert(it1.next() == expected[i]);
        assert(it2.next(t) == expected[i]);
    }
    assert(!it1.hasNext() && !it2.hasNext());

    // Empty tree check
    EagerBSTIterator e1(t, -1);
    LazyBSTIterator e2(t, -1);
    assert(!e1.hasNext() && !e2.hasNext());

    cout << "LC #173 BST Iterator: Eager & Lazy passed\n";
    return 0;
}
