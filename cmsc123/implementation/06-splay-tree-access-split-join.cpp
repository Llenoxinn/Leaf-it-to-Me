#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

class SplayNode {
public:
    int item;
    SplayNode *left, *right, *parent;
    SplayNode(int x) : item(x), left(NULL), right(NULL), parent(NULL) {}
};

class SplayTree {
private:
    SplayNode *root;

    void leftRotate(SplayNode *x) {
        SplayNode *y = x->right, *p = x->parent;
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
        SplayNode *y = x->left, *p = x->parent;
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
            SplayNode *p = x->parent, *g = p->parent;
            if (g == NULL) {
                if (x == p->left) rightRotate(p);
                else leftRotate(p);
            } else if (x == p->left && p == g->left) {
                rightRotate(g);
                rightRotate(p);
            } else if (x == p->right && p == g->right) {
                leftRotate(g);
                leftRotate(p);
            } else if (x == p->right && p == g->left) {
                leftRotate(p);
                rightRotate(g);
            } else {
                rightRotate(p);
                leftRotate(g);
            }
        }
    }

    void destroy(SplayNode *n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    void inOrder(SplayNode *n, vector<int> &out) {
        if (n == NULL) return;
        inOrder(n->left, out);
        out.push_back(n->item);
        inOrder(n->right, out);
    }

public:
    SplayTree() : root(NULL) {}
    ~SplayTree() { destroy(root); root = NULL; }

    bool access(int x) {
        if (root == NULL) return false;
        SplayNode *curr = root, *last = NULL;
        while (curr != NULL) {
            last = curr;
            if (x == curr->item) { splay(curr); return true; }
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        splay(last);
        return false;
    }

    void insert(int x) {
        if (root == NULL) { root = new SplayNode(x); return; }
        if (access(x)) return;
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

    bool remove(int x) {
        if (!access(x)) return false;
        SplayNode *L = root->left, *R = root->right;
        if (L != NULL) L->parent = NULL;
        if (R != NULL) R->parent = NULL;
        delete root;
        if (L == NULL) {
            root = R;
        } else {
            root = L;
            SplayNode *m = root;
            while (m->right != NULL) m = m->right;
            splay(m);
            root->right = R;
            if (R != NULL) R->parent = root;
        }
        return true;
    }

    int rootItem() { return root == NULL ? -1 : root->item; }
    vector<int> sorted() { vector<int> out; inOrder(root, out); return out; }
};

int main() {
    SplayTree st;
    for (int v : {30, 20, 40, 10, 25, 35, 45}) st.insert(v);
    st.insert(33);
    assert(st.rootItem() == 33);
    assert(st.remove(35));
    assert(st.rootItem() == 33);
    assert(st.access(10) && st.rootItem() == 10);
    vector<int> exp = {10, 20, 25, 30, 33, 40, 45};
    assert(st.sorted() == exp);

    cout << "Part 1.06 SplayTree (access, split, join, insert, remove): passed\n";
    return 0;
}
