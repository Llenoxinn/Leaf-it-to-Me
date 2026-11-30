#include <cassert>
#include <iostream>

using namespace std;

class Node {
public:
    int item;
    Node *left, *right, *parent;
    Node(int x) : item(x), left(NULL), right(NULL), parent(NULL) {}
};

class LineageBST {
private:
    Node *root;

    void destroy(Node *n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

    bool verifyLinks(Node *n, Node *expectedParent) {
        if (n == NULL) return true;
        if (n->parent != expectedParent) return false;
        return verifyLinks(n->left, n) && verifyLinks(n->right, n);
    }

public:
    LineageBST() : root(NULL) {}
    ~LineageBST() { destroy(root); root = NULL; }

    void insert(int x) {
        if (root == NULL) { root = new Node(x); return; }
        Node *curr = root, *prev = NULL;
        while (curr != NULL) {
            prev = curr;
            if (x == curr->item) return;
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        Node *n = new Node(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
    }

    Node *find(int x) {
        Node *curr = root;
        while (curr != NULL) {
            if (x == curr->item) return curr;
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        return NULL;
    }

    bool ancestor(int a, int b) {
        if (a == b) return false;
        Node *curr = find(a);
        if (curr == NULL) return false;
        while (curr != NULL) {
            if (b == curr->item) return true;
            curr = (b < curr->item) ? curr->left : curr->right;
        }
        return false;
    }

    bool descendant(int a, int b) {
        return ancestor(b, a);
    }

    Node *successor(Node *n) {
        if (n == NULL) return NULL;
        if (n->right != NULL) {
            Node *curr = n->right;
            while (curr->left != NULL) curr = curr->left;
            return curr;
        }
        Node *p = n->parent;
        while (p != NULL && n == p->right) {
            n = p;
            p = p->parent;
        }
        return p;
    }

    bool remove(int x) {
        Node *z = find(x);
        if (z == NULL) return false;
        if (z->left != NULL && z->right != NULL) {
            Node *succ = z->right;
            while (succ->left != NULL) succ = succ->left;
            z->item = succ->item;
            z = succ;
        }
        Node *child = (z->left != NULL) ? z->left : z->right;
        if (child != NULL) child->parent = z->parent;
        if (z->parent == NULL) root = child;
        else if (z->parent->left == z) z->parent->left = child;
        else z->parent->right = child;
        delete z;
        return true;
    }

    bool checkIntegrity() { return verifyLinks(root, NULL); }
};

int main() {
    LineageBST bst;
    int seq[] = {50, 25, 80, 10, 36, 60, 91, 29, 55, 76};
    for (int i = 0; i < 10; i++) bst.insert(seq[i]);

    assert(bst.ancestor(50, 29));
    assert(bst.descendant(76, 80));
    assert(!bst.ancestor(50, 50)); // proper ancestor only!
    assert(!bst.ancestor(25, 80));

    assert(bst.successor(bst.find(36))->item == 50);
    assert(bst.successor(bst.find(50))->item == 55);
    assert(bst.successor(bst.find(91)) == NULL);

    // Stress-test all 3 remove cases & parent pointer integrity
    assert(bst.remove(29)); // leaf
    assert(bst.checkIntegrity());
    assert(bst.remove(60)); // 2 children where successor 76 is direct right child
    assert(bst.checkIntegrity());
    assert(bst.remove(50)); // root with 2 children
    assert(bst.checkIntegrity());
    assert(bst.remove(80));
    assert(bst.checkIntegrity());

    cout << "Part 1.02 LineageBST (MP 11 + safe remove): passed\n";
    return 0;
}
