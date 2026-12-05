#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

class BSTADT {
private:
    class Node {
    public:
        int item;
        Node *left, *right, *parent;
        Node(int x) : item(x), left(NULL), right(NULL), parent(NULL) {}
    };

    Node *root;
    int size;

    Node *findNode(int x) {
        Node *curr = root;
        while (curr != NULL) {
            if (x == curr->item) return curr;
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        return NULL;
    }

    Node *successorNode(Node *n) {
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

    Node *predecessorNode(Node *n) {
        if (n == NULL) return NULL;
        if (n->left != NULL) {
            Node *curr = n->left;
            while (curr->right != NULL) curr = curr->right;
            return curr;
        }
        Node *p = n->parent;
        while (p != NULL && n == p->left) {
            n = p;
            p = p->parent;
        }
        return p;
    }

    void destroy(Node *n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    BSTADT() : root(NULL), size(0) {}
    ~BSTADT() { destroy(root); root = NULL; size = 0; }

    void insert(int x) {
        if (root == NULL) { root = new Node(x); size++; return; }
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
        size++;
    }

    void remove(int x) {
        Node *z = findNode(x);
        if (z == NULL) return;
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
        size--;
    }

    bool search(int x) { return findNode(x) != NULL; }

    bool hasSuccessor(int x) {
        Node *n = findNode(x);
        return successorNode(n) != NULL;
    }

    int successor(int x) {
        return successorNode(findNode(x))->item;
    }

    bool hasPredecessor(int x) {
        Node *n = findNode(x);
        return predecessorNode(n) != NULL;
    }

    int predecessor(int x) {
        return predecessorNode(findNode(x))->item;
    }

    int getSize() { return size; }
};

bool findFloor(BSTADT &tree, int target, int &out) {
    if (tree.search(target)) { out = target; return true; }
    tree.insert(target);
    bool ok = tree.hasPredecessor(target);
    if (ok) out = tree.predecessor(target);
    tree.remove(target);
    return ok;
}

bool findCeil(BSTADT &tree, int target, int &out) {
    if (tree.search(target)) { out = target; return true; }
    tree.insert(target);
    bool ok = tree.hasSuccessor(target);
    if (ok) out = tree.successor(target);
    tree.remove(target);
    return ok;
}

int findClosest(BSTADT &tree, int target) {
    if (tree.search(target)) return target;
    int fl = 0, cl = 0;
    bool hasFl = findFloor(tree, target, fl);
    bool hasCl = findCeil(tree, target, cl);
    if (!hasFl) return cl;
    if (!hasCl) return fl;
    if (abs(target - fl) <= abs(cl - target)) return fl;
    return cl;
}

int main() {
    BSTADT bst;
    int vals[] = {10, 25, 36, 50, 80, 91};
    for (int i = 0; i < 6; i++) bst.insert(vals[i]);

    int fl = 0, cl = 0;
    assert(findFloor(bst, 40, fl) && fl == 36);
    assert(findCeil(bst, 40, cl) && cl == 50);
    assert(!findFloor(bst, 5, fl));
    assert(!findCeil(bst, 100, cl));

    assert(findClosest(bst, 40) == 36);
    assert(findClosest(bst, 43) == 36); // tie: |43-36|==7 == |50-43| -> smaller 36
    assert(findClosest(bst, 44) == 50);
    assert(findClosest(bst, 80) == 80);
    assert(bst.getSize() == 6); // untouched!

    cout << "Part 2.03 ADT Floor, Ceil & Closest: passed\n";
    return 0;
}
