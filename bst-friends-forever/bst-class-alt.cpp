#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

// Alternative OOP / class-encapsulated BST with transplant(), predecessor(), and ~BST()
class BSTNode {
public:
    int item;
    BSTNode *left;
    BSTNode *right;
    BSTNode *parent;

    BSTNode(int x) {
        item = x;
        left = right = parent = NULL;
    }
};

class BST {
private:
    BSTNode *root;

    void destroyHelper(BSTNode *n) {
        if (n == NULL) return;
        destroyHelper(n->left);
        destroyHelper(n->right);
        delete n;
    }

    void transplant(BSTNode *u, BSTNode *v) {
        if (u->parent == NULL) root = v;
        else if (u == u->parent->left) u->parent->left = v;
        else u->parent->right = v;
        if (v != NULL) v->parent = u->parent;
    }

    void inOrderHelper(BSTNode *r, vector<int> &out) {
        if (r == NULL) return;
        inOrderHelper(r->left, out);
        out.push_back(r->item);
        inOrderHelper(r->right, out);
    }

public:
    BST() { root = NULL; }
    ~BST() { destroyHelper(root); root = NULL; }

    void insert(int x) {
        if (root == NULL) {
            root = new BSTNode(x);
            return;
        }
        BSTNode *curr = root, *prev = NULL;
        while (curr != NULL) {
            prev = curr;
            if (x == curr->item) return;
            if (x < curr->item) curr = curr->left;
            else curr = curr->right;
        }
        BSTNode *n = new BSTNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
    }

    BSTNode *findNode(int x) {
        BSTNode *curr = root;
        while (curr != NULL) {
            if (x == curr->item) return curr;
            if (x < curr->item) curr = curr->left;
            else curr = curr->right;
        }
        return NULL;
    }

    BSTNode *minNode(BSTNode *r) {
        while (r != NULL && r->left != NULL) r = r->left;
        return r;
    }

    BSTNode *maxNode(BSTNode *r) {
        while (r != NULL && r->right != NULL) r = r->right;
        return r;
    }

    BSTNode *successor(BSTNode *n) {
        if (n == NULL) return NULL;
        if (n->right != NULL) return minNode(n->right);
        BSTNode *p = n->parent;
        while (p != NULL && n == p->right) { n = p; p = p->parent; }
        return p;
    }

    BSTNode *predecessor(BSTNode *n) {
        if (n == NULL) return NULL;
        if (n->left != NULL) return maxNode(n->left);
        BSTNode *p = n->parent;
        while (p != NULL && n == p->left) { n = p; p = p->parent; }
        return p;
    }

    bool remove(int x) {
        BSTNode *z = findNode(x);
        if (z == NULL) return false;
        if (z->left == NULL) {
            transplant(z, z->right);
            delete z;
        } else if (z->right == NULL) {
            transplant(z, z->left);
            delete z;
        } else {
            BSTNode *succ = minNode(z->right);
            z->item = succ->item;
            transplant(succ, succ->right);
            delete succ;
        }
        return true;
    }

    vector<int> inOrder() {
        vector<int> out;
        inOrderHelper(root, out);
        return out;
    }
};

int main() {
    BST tree;
    int vals[] = {50, 25, 36, 10, 80, 91, 84, 29};
    for (int i = 0; i < 8; i++) tree.insert(vals[i]);

    assert(tree.predecessor(tree.findNode(50))->item == 36);
    assert(tree.successor(tree.findNode(50))->item == 80);
    assert(tree.remove(84));
    assert(tree.remove(80));
    tree.insert(60);
    tree.insert(55);
    assert(tree.remove(50));

    vector<int> expected = {10, 25, 29, 36, 55, 60, 91};
    assert(tree.inOrder() == expected);
    cout << "All alternative OOP BST assertions passed.\n";
    return 0;
}
