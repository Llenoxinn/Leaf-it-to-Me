#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

// Splay Tree matching CMSC 123 slides (zig, zig-zig, zig-zag, split, join, insert, remove)
class SplayNode {
public:
    int item;
    SplayNode *left, *right, *parent;

    SplayNode(int x) {
        item = x;
        left = right = parent = NULL;
    }
};

class SplayTree {
private:
    SplayNode *root;

    void leftRotate(SplayNode *x) {
        SplayNode *y = x->right;
        SplayNode *p = x->parent;
        x->right = y->left;
        if (y->left != NULL) y->left->parent = x;
        y->left = x;
        x->parent = y;
        y->parent = p;
        if (p == NULL) root = y;
        else if (p->left == x) p->left = y;
        else p->right = y;
    }

    void rightRotate(SplayNode *x) {
        SplayNode *y = x->left;
        SplayNode *p = x->parent;
        x->left = y->right;
        if (y->right != NULL) y->right->parent = x;
        y->right = x;
        x->parent = y;
        y->parent = p;
        if (p == NULL) root = y;
        else if (p->left == x) p->left = y;
        else p->right = y;
    }

    void splay(SplayNode *x) {
        if (x == NULL) return;
        while (x->parent != NULL) {
            SplayNode *p = x->parent;
            SplayNode *g = p->parent;
            if (g == NULL) {
                // Zig (single rotation)
                if (x == p->left) rightRotate(p);
                else leftRotate(p);
            } else if (x == p->left && p == g->left) {
                // Zig-Zig (left-left): rotate grandparent FIRST, then parent
                rightRotate(g);
                rightRotate(p);
            } else if (x == p->right && p == g->right) {
                // Zig-Zig (right-right): rotate grandparent FIRST, then parent
                leftRotate(g);
                leftRotate(p);
            } else if (x == p->right && p == g->left) {
                // Zig-Zag (left-right): rotate parent FIRST, then grandparent
                leftRotate(p);
                rightRotate(g);
            } else {
                // Zig-Zag (right-left): rotate parent FIRST, then grandparent
                rightRotate(p);
                leftRotate(g);
            }
        }
    }

    void inOrderHelper(SplayNode *n, vector<int> &out) {
        if (n == NULL) return;
        inOrderHelper(n->left, out);
        out.push_back(n->item);
        inOrderHelper(n->right, out);
    }

    void destroyHelper(SplayNode *n) {
        if (n == NULL) return;
        destroyHelper(n->left);
        destroyHelper(n->right);
        delete n;
    }

public:
    SplayTree() { root = NULL; }
    ~SplayTree() { destroyHelper(root); root = NULL; }

    // access(i): splays i if found, or the last non-null visited node if absent
    bool access(int x) {
        if (root == NULL) return false;
        SplayNode *curr = root;
        SplayNode *last = NULL;
        while (curr != NULL) {
            last = curr;
            if (x == curr->item) {
                splay(curr);
                return true;
            }
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        splay(last);
        return false;
    }

    // Lecture insert via split(x): new key becomes root
    void insert(int x) {
        if (root == NULL) {
            root = new SplayNode(x);
            return;
        }
        if (access(x)) return; // already present (now at root)

        SplayNode *n = new SplayNode(x);
        if (x < root->item) {
            n->right = root;
            n->left = root->left;
            if (root->left != NULL) root->left->parent = n;
            root->left = NULL;
            root->parent = n;
        } else {
            n->left = root;
            n->right = root->right;
            if (root->right != NULL) root->right->parent = n;
            root->right = NULL;
            root->parent = n;
        }
        root = n;
    }

    // Lecture remove(x): access(x), delete root, join(L, R)
    bool remove(int x) {
        if (!access(x)) return false;

        SplayNode *L = root->left;
        SplayNode *R = root->right;
        if (L != NULL) L->parent = NULL;
        if (R != NULL) R->parent = NULL;
        delete root;

        if (L == NULL) {
            root = R;
        } else {
            // join(L, R): splay max element of L to root, then attach R as right child
            root = L;
            SplayNode *maxL = root;
            while (maxL->right != NULL) maxL = maxL->right;
            splay(maxL);
            root->right = R;
            if (R != NULL) R->parent = root;
        }
        return true;
    }

    int rootItem() { return root == NULL ? -1 : root->item; }

    vector<int> inOrder() {
        vector<int> out;
        inOrderHelper(root, out);
        return out;
    }
};

int main() {
    SplayTree st;
    int init[] = {30, 20, 40, 10, 25, 35, 45};
    for (int i = 0; i < 7; i++) st.insert(init[i]);

    // Lecture trace: insert(33) -> 33 becomes root
    st.insert(33);
    assert(st.rootItem() == 33);

    // Lecture trace: remove(35) -> access(35), delete 35, join(L, R) -> 33 becomes root!
    assert(st.remove(35));
    assert(st.rootItem() == 33);

    // Access existing key -> moves to root
    assert(st.access(10));
    assert(st.rootItem() == 10);

    // Access missing key (27) -> splays closest visited node
    assert(!st.access(27));
    assert(st.rootItem() == 25 || st.rootItem() == 30);

    vector<int> expected = {10, 20, 25, 30, 33, 40, 45};
    assert(st.inOrder() == expected);

    cout << "Inorder after splay ops: ";
    for (int v : st.inOrder()) cout << v << " ";
    cout << "\nAll Splay Tree assertions passed.\n";
    return 0;
}
