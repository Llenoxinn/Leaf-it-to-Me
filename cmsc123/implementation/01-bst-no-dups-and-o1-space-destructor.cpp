#include <cassert>
#include <iostream>

using namespace std;

class Node {
public:
    int item;
    Node *left, *right, *parent;
    Node(int x) : item(x), left(NULL), right(NULL), parent(NULL) {}
};

class UniqueBST {
private:
    Node *root;
    int size;

public:
    UniqueBST() : root(NULL), size(0) {}

    // Direct iterative O(n)-time, O(1)-extra-space destructor (NO recursion, NO remove())
    ~UniqueBST() {
        Node *curr = root;
        while (curr != NULL) {
            if (curr->left != NULL) {
                curr = curr->left;
            } else if (curr->right != NULL) {
                curr = curr->right;
            } else {
                Node *p = curr->parent;
                if (p != NULL) {
                    if (p->left == curr) p->left = NULL;
                    else p->right = NULL;
                }
                delete curr;
                curr = p;
            }
        }
        root = NULL;
        size = 0;
    }

    // Single-pass insert rejecting duplicates WITHOUT calling search()
    bool insert(int x) {
        if (root == NULL) {
            root = new Node(x);
            size = 1;
            return true;
        }
        Node *curr = root;
        Node *prev = NULL;
        while (curr != NULL) {
            prev = curr;
            if (x == curr->item) return false; // duplicate rejected before allocation!
            if (x < curr->item) curr = curr->left;
            else curr = curr->right;
        }
        Node *n = new Node(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        size++;
        return true;
    }

    int getSize() { return size; }
};

int main() {
    {
        UniqueBST bst;
        assert(bst.insert(50));
        assert(bst.insert(25));
        assert(bst.insert(75));
        assert(bst.insert(10));
        assert(bst.insert(35));
        assert(!bst.insert(25)); // duplicate!
        assert(!bst.insert(50)); // duplicate root!
        assert(bst.getSize() == 5);
    } // O(1)-space destructor runs cleanly here!

    {
        UniqueBST emptyTree;
        assert(emptyTree.getSize() == 0);
    }

    cout << "Part 1.01 UniqueBST + O(1)-space destructor: passed\n";
    return 0;
}
