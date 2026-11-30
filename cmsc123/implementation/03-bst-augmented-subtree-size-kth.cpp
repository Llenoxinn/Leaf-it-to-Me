#include <cassert>
#include <iostream>

using namespace std;

class OrderNode {
public:
    int item;
    int subtreeSize;
    OrderNode *left, *right, *parent;
    OrderNode(int x) : item(x), subtreeSize(1), left(NULL), right(NULL), parent(NULL) {}
};

class OrderStatBST {
private:
    OrderNode *root;

    int sizeOf(OrderNode *n) { return n == NULL ? 0 : n->subtreeSize; }

    void destroy(OrderNode *n) {
        if (n == NULL) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    OrderStatBST() : root(NULL) {}
    ~OrderStatBST() { destroy(root); root = NULL; }

    bool insert(int x) {
        if (root == NULL) {
            root = new OrderNode(x);
            return true;
        }
        OrderNode *curr = root, *prev = NULL;
        while (curr != NULL) {
            prev = curr;
            if (x == curr->item) return false;
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        OrderNode *n = new OrderNode(x);
        n->parent = prev;
        if (x < prev->item) prev->left = n;
        else prev->right = n;

        // Propagate subtreeSize upward
        OrderNode *up = prev;
        while (up != NULL) {
            up->subtreeSize++;
            up = up->parent;
        }
        return true;
    }

    bool remove(int x) {
        OrderNode *z = root;
        while (z != NULL && z->item != x) {
            z = (x < z->item) ? z->left : z->right;
        }
        if (z == NULL) return false;

        if (z->left != NULL && z->right != NULL) {
            OrderNode *succ = z->right;
            while (succ->left != NULL) succ = succ->left;
            z->item = succ->item;
            z = succ;
        }

        OrderNode *child = (z->left != NULL) ? z->left : z->right;
        OrderNode *up = z->parent;
        if (child != NULL) child->parent = up;
        if (up == NULL) root = child;
        else if (up->left == z) up->left = child;
        else up->right = child;
        delete z;

        while (up != NULL) {
            up->subtreeSize--;
            up = up->parent;
        }
        return true;
    }

    // O(h) time, O(1) extra space!
    int kthSmallest(int k) {
        if (k < 1 || k > sizeOf(root)) throw 404;
        OrderNode *curr = root;
        while (curr != NULL) {
            int leftCount = sizeOf(curr->left);
            if (k == leftCount + 1) return curr->item;
            if (k <= leftCount) {
                curr = curr->left;
            } else {
                k -= (leftCount + 1);
                curr = curr->right;
            }
        }
        throw 404;
    }

    // Number of elements strictly less than x in O(h) time
    int rank(int x) {
        int lessCount = 0;
        OrderNode *curr = root;
        while (curr != NULL) {
            if (x <= curr->item) {
                curr = curr->left;
            } else {
                lessCount += sizeOf(curr->left) + 1;
                curr = curr->right;
            }
        }
        return lessCount;
    }
};

int main() {
    OrderStatBST bst;
    int vals[] = {50, 20, 70, 10, 30, 60, 80};
    for (int i = 0; i < 7; i++) assert(bst.insert(vals[i]));

    assert(bst.kthSmallest(1) == 10);
    assert(bst.kthSmallest(4) == 50);
    assert(bst.kthSmallest(7) == 80);
    assert(bst.rank(50) == 3);
    assert(bst.rank(35) == 3);

    assert(bst.remove(50)); // removes root (2 children)
    assert(bst.kthSmallest(4) == 60);
    assert(bst.kthSmallest(6) == 80);
    assert(bst.rank(60) == 3);

    cout << "Part 1.03 OrderStatBST (subtreeSize O(h) kth & rank): passed\n";
    return 0;
}
