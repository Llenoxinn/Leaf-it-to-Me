#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

using namespace std;

// Alternative full AVL implementation with remove() and automated balance verifier
class AVLNode {
public:
    int item, height, balance;
    AVLNode *left, *right, *parent;

    AVLNode(int x) {
        item = x;
        height = 0;
        balance = 0;
        left = right = parent = NULL;
    }
};

class AVLTree {
private:
    AVLNode *root;

    int heightOf(AVLNode *n) { return n == NULL ? -1 : n->height; }

    void updateMeta(AVLNode *n) {
        if (n == NULL) return;
        int lh = heightOf(n->left);
        int rh = heightOf(n->right);
        n->height = 1 + (lh > rh ? lh : rh);
        n->balance = rh - lh;
    }

    AVLNode *leftRotate(AVLNode *n) {
        AVLNode *p = n->parent, *r = n->right, *rl = r->left;
        r->left = n;
        n->parent = r;
        n->right = rl;
        if (rl != NULL) rl->parent = n;
        r->parent = p;
        if (p == NULL) root = r;
        else if (p->left == n) p->left = r;
        else p->right = r;
        updateMeta(n);
        updateMeta(r);
        return r;
    }

    AVLNode *rightRotate(AVLNode *n) {
        AVLNode *p = n->parent, *l = n->left, *lr = l->right;
        l->right = n;
        n->parent = l;
        n->left = lr;
        if (lr != NULL) lr->parent = n;
        l->parent = p;
        if (p == NULL) root = l;
        else if (p->left == n) p->left = l;
        else p->right = l;
        updateMeta(n);
        updateMeta(l);
        return l;
    }

    void rebalanceUpward(AVLNode *curr) {
        while (curr != NULL) {
            updateMeta(curr);
            if (curr->balance > 1) {
                if (curr->right->balance < 0) rightRotate(curr->right);
                curr = leftRotate(curr);
            } else if (curr->balance < -1) {
                if (curr->left->balance > 0) leftRotate(curr->left);
                curr = rightRotate(curr);
            }
            curr = curr->parent;
        }
    }

    void transplant(AVLNode *u, AVLNode *v) {
        if (u->parent == NULL) root = v;
        else if (u->parent->left == u) u->parent->left = v;
        else u->parent->right = v;
        if (v != NULL) v->parent = u->parent;
    }

    AVLNode *minNode(AVLNode *n) {
        while (n != NULL && n->left != NULL) n = n->left;
        return n;
    }

    bool verifyAVL(AVLNode *n, int &h) {
        if (n == NULL) { h = -1; return true; }
        int lh = -1, rh = -1;
        if (!verifyAVL(n->left, lh) || !verifyAVL(n->right, rh)) return false;
        if (abs(rh - lh) > 1) return false;
        h = 1 + (lh > rh ? lh : rh);
        return n->height == h;
    }

    void inOrderHelper(AVLNode *n, vector<int> &out) {
        if (n == NULL) return;
        inOrderHelper(n->left, out);
        out.push_back(n->item);
        inOrderHelper(n->right, out);
    }

    void destroyHelper(AVLNode *n) {
        if (n == NULL) return;
        destroyHelper(n->left);
        destroyHelper(n->right);
        delete n;
    }

public:
    AVLTree() { root = NULL; }
    ~AVLTree() { destroyHelper(root); root = NULL; }

    void insert(int x) {
        if (root == NULL) { root = new AVLNode(x); return; }
        AVLNode *curr = root, *prev = NULL;
        while (curr != NULL) {
            prev = curr;
            if (x == curr->item) return;
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        AVLNode *n = new AVLNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        rebalanceUpward(prev);
    }

    bool remove(int x) {
        AVLNode *z = root;
        while (z != NULL && z->item != x) {
            z = (x < z->item) ? z->left : z->right;
        }
        if (z == NULL) return false;

        AVLNode *rebalanceStart = NULL;
        if (z->left == NULL) {
            rebalanceStart = z->parent;
            transplant(z, z->right);
            delete z;
        } else if (z->right == NULL) {
            rebalanceStart = z->parent;
            transplant(z, z->left);
            delete z;
        } else {
            AVLNode *succ = minNode(z->right);
            z->item = succ->item;
            rebalanceStart = succ->parent;
            transplant(succ, succ->right);
            delete succ;
        }
        rebalanceUpward(rebalanceStart);
        return true;
    }

    int rootItem() { return root == NULL ? -1 : root->item; }

    bool isValidAVL() {
        int h = -1;
        return verifyAVL(root, h);
    }

    vector<int> inOrder() {
        vector<int> out;
        inOrderHelper(root, out);
        return out;
    }
};

int main() {
    AVLTree tree;
    int seq[] = {10, 20, 30, 40, 50, 60, 70, 80, 71, 61, 51, 41, 31, 21, 11};
    for (int i = 0; i < 15; i++) {
        tree.insert(seq[i]);
        assert(tree.isValidAVL());
    }
    assert(tree.rootItem() == 60);

    // Lecture delete(80) -> triggers rightRotate(60) -> new root 40
    assert(tree.remove(80));
    assert(tree.isValidAVL());
    assert(tree.rootItem() == 40);

    vector<int> expected = {10, 11, 20, 21, 30, 31, 40, 41, 50, 51, 60, 61, 70, 71};
    assert(tree.inOrder() == expected);
    cout << "All alternative AVL (with delete) assertions passed.\n";
    return 0;
}
