#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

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

    void rinsertHelper(BSTNode **r, BSTNode *parentNode, int x) {
        if (*r == NULL) {
            *r = new BSTNode(x);
            (*r)->parent = parentNode;
            return;
        }
        if (x < (*r)->item) {
            rinsertHelper(&((*r)->left), *r, x);
        } else if (x > (*r)->item) {
            rinsertHelper(&((*r)->right), *r, x);
        }
    }

    bool rsearchHelper(BSTNode *r, int x) {
        if (r == NULL) return false;
        if (x == r->item) return true;
        if (x < r->item) return rsearchHelper(r->left, x);
        return rsearchHelper(r->right, x);
    }

    int countHelper(BSTNode *n) {
        if (n == NULL) return 0;
        return 1 + countHelper(n->left) + countHelper(n->right);
    }

    int heightHelper(BSTNode *n) {
        if (n == NULL) return -1;
        int lh = heightHelper(n->left);
        int rh = heightHelper(n->right);
        return 1 + (lh > rh ? lh : rh);
    }

    void inOrderHelper(BSTNode *r, vector<int> &out) {
        if (r == NULL) return;
        inOrderHelper(r->left, out);
        out.push_back(r->item);
        inOrderHelper(r->right, out);
    }

    void destroyHelper(BSTNode *n) {
        if (n == NULL) return;
        destroyHelper(n->left);
        destroyHelper(n->right);
        delete n;
    }

    // Replace subtree rooted at u with subtree rooted at v
    void transplant(BSTNode *u, BSTNode *v) {
        if (u->parent == NULL) {
            root = v;
        } else if (u == u->parent->left) {
            u->parent->left = v;
        } else {
            u->parent->right = v;
        }
        if (v != NULL) {
            v->parent = u->parent;
        }
    }

public:
    BST() {
        root = NULL;
    }

    ~BST() {
        destroyHelper(root);
        root = NULL;
    }

    void insert(int x) {
        if (root == NULL) {
            root = new BSTNode(x);
            return;
        }
        BSTNode *curr = root;
        BSTNode *prev = NULL;
        while (curr != NULL) {
            prev = curr;
            if (x == curr->item) return; // ignore duplicates
            if (x < curr->item) curr = curr->left;
            else curr = curr->right;
        }
        BSTNode *n = new BSTNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
    }

    void rinsert(int x) {
        rinsertHelper(&root, NULL, x);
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

    bool search(int x) {
        return findNode(x) != NULL;
    }

    bool rsearch(int x) {
        return rsearchHelper(root, x);
    }

    BSTNode *minNode(BSTNode *r) {
        if (r == NULL) return NULL;
        while (r->left != NULL) r = r->left;
        return r;
    }

    BSTNode *maxNode(BSTNode *r) {
        if (r == NULL) return NULL;
        while (r->right != NULL) r = r->right;
        return r;
    }

    int minimum() {
        BSTNode *m = minNode(root);
        if (m == NULL) throw 404;
        return m->item;
    }

    int maximum() {
        BSTNode *m = maxNode(root);
        if (m == NULL) throw 404;
        return m->item;
    }

    // Lecture quiz: inorder successor using parent pointers
    BSTNode *successor(BSTNode *n) {
        if (n == NULL) return NULL;
        if (n->right != NULL) return minNode(n->right);
        BSTNode *p = n->parent;
        while (p != NULL && n == p->right) {
            n = p;
            p = p->parent;
        }
        return p;
    }

    BSTNode *predecessor(BSTNode *n) {
        if (n == NULL) return NULL;
        if (n->left != NULL) return maxNode(n->left);
        BSTNode *p = n->parent;
        while (p != NULL && n == p->left) {
            n = p;
            p = p->parent;
        }
        return p;
    }

    // Bug-free 3-case remove (safe for ~BST())
    bool remove(int x) {
        BSTNode *z = findNode(x);
        if (z == NULL) return false;

        if (z->left == NULL) {
            // Case 1 (leaf) & Case 2 (right child only)
            transplant(z, z->right);
            delete z;
        } else if (z->right == NULL) {
            // Case 2 (left child only)
            transplant(z, z->left);
            delete z;
        } else {
            // Case 3 (two children): copy inorder successor and splice it out
            BSTNode *succ = minNode(z->right);
            z->item = succ->item;
            transplant(succ, succ->right);
            delete succ;
        }
        return true;
    }

    int count() {
        return countHelper(root);
    }

    int height() {
        return heightHelper(root);
    }

    vector<int> inOrder() {
        vector<int> out;
        inOrderHelper(root, out);
        return out;
    }

    void levelOrder() {
        if (root == NULL) return;
        queue<BSTNode*> q;
        q.push(root);
        while (!q.empty()) {
            BSTNode *d = q.front();
            q.pop();
            cout << d->item << " ";
            if (d->left != NULL) q.push(d->left);
            if (d->right != NULL) q.push(d->right);
        }
        cout << "\n";
    }
};

int main() {
    // Lecture insert sequence: 50, 25, 36, 10, 80, 91, 84, 29
    BST tree;
    int vals[] = {50, 25, 36, 10, 80, 91, 84, 29};
    for (int i = 0; i < 8; i++) tree.insert(vals[i]);

    assert(tree.count() == 8);
    assert(tree.minimum() == 10);
    assert(tree.maximum() == 91);
    assert(tree.height() == 3);
    assert(tree.search(84) && tree.rsearch(29));
    assert(!tree.search(52));

    // Successor & Predecessor checks
    assert(tree.successor(tree.findNode(36))->item == 50);
    assert(tree.successor(tree.findNode(50))->item == 80);
    assert(tree.successor(tree.findNode(91)) == NULL);
    assert(tree.predecessor(tree.findNode(50))->item == 36);

    // Case 1: remove leaf (84)
    assert(tree.remove(84));
    assert(!tree.search(84));
    assert(tree.count() == 7);

    // Case 2: remove 1-child node (80 -> child 91)
    assert(tree.remove(80));
    assert(!tree.search(80));
    assert(tree.findNode(91)->parent == tree.findNode(50));

    // Case 3: remove 2-children root (50)
    tree.rinsert(60);
    tree.rinsert(55);
    assert(tree.remove(50));
    assert(!tree.search(50));
    vector<int> expected = {10, 25, 29, 36, 55, 60, 91};
    assert(tree.inOrder() == expected);

    cout << "Level order after removals: ";
    tree.levelOrder();
    cout << "Inorder: ";
    for (int x : tree.inOrder()) cout << x << " ";
    cout << "\nAll BST assertions passed (destructor will run cleanly).\n";
    return 0;
}
