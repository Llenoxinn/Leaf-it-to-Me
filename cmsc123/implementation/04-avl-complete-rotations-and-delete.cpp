#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

class node {
public:
    int item, height, balance, child;
    node *left, *right, *parent;
    node(int x) : item(x), height(0), balance(0), child(0),
                  left(NULL), right(NULL), parent(NULL) {}
};

class avl {
private:
    node *root;

    int height(node *n) { return n == NULL ? -1 : n->height; }

    void update(node *n) {
        int lh = height(n->left);
        int rh = height(n->right);
        n->height = 1 + max(lh, rh);
        if (lh > rh) n->balance = -1;
        else if (rh > lh) n->balance = 1;
        else n->balance = 0;
    }

    void leftrotate(node *n) {
        node *p = n->parent;
        node *r = n->right;
        node *l = r->left;
        r->left = n;
        n->parent = r;
        r->parent = p;
        n->right = l;
        if (l != NULL) { l->parent = n; l->child = 1; }
        r->child = n->child;
        n->child = -1;
        if (p != NULL) {
            if (r->child == 1) p->right = r;
            else p->left = r;
        } else {
            root = r;
            r->child = 0;
        }
        update(n);
        update(r);
    }

    void rightrotate(node *n) {
        node *p = n->parent;
        node *l = n->left;
        node *r = l->right;
        l->right = n;
        n->parent = l;
        l->parent = p;
        n->left = r;
        if (r != NULL) { r->parent = n; r->child = -1; }
        l->child = n->child;
        n->child = 1;
        if (p != NULL) {
            if (l->child == 1) p->right = l;
            else p->left = l;
        } else {
            root = l;
            l->child = 0;
        }
        update(n);
        update(l);
    }

    void leftrightrotate(node *n) {
        leftrotate(n->left);
        rightrotate(n);
    }

    void rightleftrotate(node *n) {
        rightrotate(n->right);
        leftrotate(n);
    }

    void rebalanceUp(node *curr) {
        while (curr != NULL) {
            int lh = height(curr->left);
            int rh = height(curr->right);
            update(curr);
            if (abs(lh - rh) > 1) {
                if (rh > lh) {
                    if (curr->right->balance < 0) rightleftrotate(curr);
                    else leftrotate(curr);
                } else {
                    if (curr->left->balance > 0) leftrightrotate(curr);
                    else rightrotate(curr);
                }
                curr = curr->parent;
            }
            curr = curr->parent;
        }
    }

    void destroy(node *n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    bool verify(node *n, int &h) {
        if (n == NULL) { h = -1; return true; }
        int lh = -1, rh = -1;
        if (!verify(n->left, lh) || !verify(n->right, rh)) return false;
        if (abs(lh - rh) > 1) return false;
        h = 1 + max(lh, rh);
        return n->height == h;
    }

public:
    avl() : root(NULL) {}
    ~avl() { destroy(root); root = NULL; }

    void insert(int x) {
        if (root == NULL) { root = new node(x); return; }
        node *tmp = root, *prev = NULL;
        while (tmp != NULL) {
            prev = tmp;
            if (x == tmp->item) return;
            tmp = (x < tmp->item) ? tmp->left : tmp->right;
        }
        node *n = new node(x);
        n->parent = prev;
        if (x < prev->item) { prev->left = n; n->child = -1; }
        else { prev->right = n; n->child = 1; }
        rebalanceUp(prev);
    }

    bool remove(int x) {
        node *z = root;
        while (z != NULL && z->item != x) {
            z = (x < z->item) ? z->left : z->right;
        }
        if (z == NULL) return false;
        if (z->left != NULL && z->right != NULL) {
            node *succ = z->right;
            while (succ->left != NULL) succ = succ->left;
            z->item = succ->item;
            z = succ;
        }
        node *childNode = (z->left != NULL) ? z->left : z->right;
        node *p = z->parent;
        if (childNode != NULL) {
            childNode->parent = p;
            childNode->child = z->child;
        }
        if (p == NULL) {
            root = childNode;
            if (root != NULL) root->child = 0;
        } else if (p->left == z) {
            p->left = childNode;
        } else {
            p->right = childNode;
        }
        delete z;
        rebalanceUp(p);
        return true;
    }

    int searchProbes(int x, bool &found) {
        node *curr = root;
        int probes = 0;
        found = false;
        while (curr != NULL) {
            probes++;
            if (x == curr->item) { found = true; return probes; }
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        return probes;
    }

    int getRoot() { return root == NULL ? -1 : root->item; }
    bool isBalanced() { int h = -1; return verify(root, h); }
};

int main() {
    // MP 12 sample check: 10 20 30 40 50 25 35
    avl mp12;
    int mpSeq[] = {10, 20, 30, 40, 50, 25, 35};
    for (int i = 0; i < 7; i++) mp12.insert(mpSeq[i]);
    bool found = false;
    int p1 = mp12.searchProbes(25, found);
    assert(found && p1 == 3);
    int p2 = mp12.searchProbes(15, found);
    assert(!found && p2 == 3);

    // Full lecture 15-insert + delete(80) check
    avl lec;
    int seq[] = {10, 20, 30, 40, 50, 60, 70, 80, 71, 61, 51, 41, 31, 21, 11};
    for (int i = 0; i < 15; i++) lec.insert(seq[i]);
    assert(lec.getRoot() == 60 && lec.isBalanced());
    assert(lec.remove(80));
    assert(lec.getRoot() == 40 && lec.isBalanced());

    cout << "Part 1.04 Complete AVL (MP 12 + delete): passed\n";
    return 0;
}
