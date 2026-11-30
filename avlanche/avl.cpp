#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

// Directly follows the CMSC 123 lecture avl.cpp & MP 12 class layout
class node {
public:
    int item, height, balance, child;
    node *left, *right, *parent;
    node();
    node(int);
};

class avl {
private:
    node *root;
    void leftrotate(node*);
    void rightrotate(node*);
    void leftrightrotate(node*);
    void rightleftrotate(node*);
    int height(node *n) {
        if (n == NULL) return -1;
        return n->height;
    }
    void update(node *n) {
        int lh = height(n->left);
        int rh = height(n->right);
        n->height = 1 + max(lh, rh);
        if (lh > rh) n->balance = -1;
        else if (rh > lh) n->balance = 1;
        else n->balance = 0;
    }
    void destroy(node *n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    avl();
    ~avl();
    void insert(int);
    int search(int); // returns comparison count (>0 if found, 0 if not found)
    int getRootItem() { return root == NULL ? -1 : root->item; }
};

node::node() {
    item = 0;
    left = right = parent = NULL;
    height = 0;
    balance = 0;
    child = 0;
}

node::node(int x) {
    item = x;
    left = right = parent = NULL;
    height = 0;
    balance = 0;
    child = 0;
}

avl::avl() {
    root = NULL;
}

avl::~avl() {
    destroy(root);
    root = NULL;
}

void avl::leftrotate(node *n) {
    node *p = n->parent;
    node *r = n->right;
    node *l = r->left;

    r->left = n;
    n->parent = r;
    r->parent = p;
    n->right = l;

    if (l != NULL) {
        l->parent = n;
        l->child = 1;
    }

    r->child = n->child;
    n->child = -1;

    if (p != NULL) {
        if (r->child == 1) p->right = r;
        else if (r->child == -1) p->left = r;
    } else {
        root = r;
        r->child = 0;
    }

    update(n);
    update(r);
}

void avl::rightrotate(node *n) {
    node *p = n->parent;
    node *l = n->left;
    node *r = l->right;

    l->right = n;
    n->parent = l;
    l->parent = p;
    n->left = r;

    if (r != NULL) {
        r->parent = n;
        r->child = -1;
    }

    l->child = n->child;
    n->child = 1;

    if (p != NULL) {
        if (l->child == 1) p->right = l;
        else if (l->child == -1) p->left = l;
    } else {
        root = l;
        l->child = 0;
    }

    update(n);
    update(l);
}

void avl::leftrightrotate(node *n) {
    leftrotate(n->left);
    rightrotate(n);
}

void avl::rightleftrotate(node *n) {
    rightrotate(n->right);
    leftrotate(n);
}

void avl::insert(int x) {
    node *n = new node(x);
    if (root == NULL) {
        root = n;
        return;
    }

    node *tmp = root, *prev = NULL;
    while (tmp != NULL) {
        prev = tmp;
        if (x < tmp->item) tmp = tmp->left;
        else tmp = tmp->right;
    }

    n->parent = prev;
    if (x < prev->item) {
        prev->left = n;
        n->child = -1;
    } else {
        prev->right = n;
        n->child = 1;
    }

    node *curr = prev;
    while (curr != NULL) {
        int lh = height(curr->left);
        int rh = height(curr->right);
        update(curr);

        int dh = abs(lh - rh);
        if (dh > 1) {
            if (curr->balance == 1 && curr->right->balance >= 0) {
                leftrotate(curr);
            } else if (curr->balance == -1 && curr->left->balance <= 0) {
                rightrotate(curr);
            } else if (curr->balance == 1 && curr->right->balance < 0) {
                rightleftrotate(curr);
            } else if (curr->balance == -1 && curr->left->balance > 0) {
                leftrightrotate(curr);
            }
            curr = curr->parent; // step to promoted subtree root
        }
        curr = curr->parent;
    }
}

int avl::search(int x) {
    node *curr = root;
    int checks = 0;
    while (curr != NULL) {
        checks++;
        if (x == curr->item) return checks;
        if (x < curr->item) curr = curr->left;
        else curr = curr->right;
    }
    return 0;
}

int main() {
    avl tree;
    // Exact 15-element lecture insertion trace
    int seq[] = {10, 20, 30, 40, 50, 60, 70, 80, 71, 61, 51, 41, 31, 21, 11};
    for (int i = 0; i < 15; i++) tree.insert(seq[i]);

    assert(tree.getRootItem() == 60);
    assert(tree.search(60) == 1);
    assert(tree.search(71) > 0);
    assert(tree.search(99) == 0);

    cout << "Root after 15 lecture inserts: " << tree.getRootItem() << "\n";
    cout << "Comparisons to find 71: " << tree.search(71) << "\n";
    cout << "All lecture-style AVL assertions passed.\n";
    return 0;
}
