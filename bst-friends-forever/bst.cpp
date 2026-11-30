#include <cassert>
#include <iostream>
#include <queue>

using namespace std;

// Directly follows the CMSC 123 lecture bst.cpp style
class node {
public:
    int item;
    node *left, *right, *parent;

    node(int x) {
        item = x;
        left = right = parent = NULL;
    }
};

void preOrder(node *r) {
    if (r != NULL) {
        cout << r->item << " ";
        preOrder(r->left);
        preOrder(r->right);
    }
}

void inOrder(node *r) {
    if (r != NULL) {
        inOrder(r->left);
        cout << r->item << " ";
        inOrder(r->right);
    }
}

void postOrder(node *r) {
    if (r != NULL) {
        postOrder(r->left);
        postOrder(r->right);
        cout << r->item << " ";
    }
}

void levelOrder(node *r) {
    if (r == NULL) return;
    queue<node*> q;
    q.push(r);
    while (!q.empty()) {
        node *d = q.front();
        q.pop();
        cout << d->item << " ";
        if (d->left != NULL) q.push(d->left);
        if (d->right != NULL) q.push(d->right);
    }
    cout << "\n";
}

// Iterative insert (sets parent pointers)
void insert(node **r, int x) {
    node *n = new node(x);
    if (*r == NULL) {
        *r = n;
        return;
    }
    node *curr = *r;
    node *prev = NULL;
    while (curr != NULL) {
        prev = curr;
        if (x < curr->item) curr = curr->left;
        else curr = curr->right;
    }
    if (x < prev->item) prev->left = n;
    else prev->right = n;
    n->parent = prev;
}

// Recursive insert (links parent pointer on return, matching MP 11)
void rinsert(node **r, int x) {
    if (*r == NULL) {
        *r = new node(x);
        return;
    }
    if (x < (*r)->item) {
        rinsert(&((*r)->left), x);
        (*r)->left->parent = *r;
    } else {
        rinsert(&((*r)->right), x);
        (*r)->right->parent = *r;
    }
}

int count(node *n) {
    if (n == NULL) return 0;
    return 1 + count(n->left) + count(n->right);
}

int height(node *n) {
    if (n == NULL) return -1;
    int lh = height(n->left);
    int rh = height(n->right);
    return 1 + (lh > rh ? lh : rh);
}

bool search(node *r, int x) {
    while (r != NULL) {
        if (x == r->item) return true;
        if (x < r->item) r = r->left;
        else r = r->right;
    }
    return false;
}

bool rsearch(node *r, int x) {
    if (r == NULL) return false;
    if (x == r->item) return true;
    if (x < r->item) return rsearch(r->left, x);
    return rsearch(r->right, x);
}

node *findNode(node *r, int x) {
    while (r != NULL) {
        if (x == r->item) return r;
        if (x < r->item) r = r->left;
        else r = r->right;
    }
    return NULL;
}

int minimum(node *r) {
    if (r == NULL) throw 404;
    while (r->left != NULL) r = r->left;
    return r->item;
}

int maximum(node *r) {
    if (r == NULL) throw 404;
    while (r->right != NULL) r = r->right;
    return r->item;
}

// Lecture quiz: inorder successor
node *successor(node *n) {
    if (n == NULL) return NULL;
    if (n->right != NULL) {
        node *curr = n->right;
        while (curr->left != NULL) curr = curr->left;
        return curr;
    }
    node *p = n->parent;
    while (p != NULL && n == p->right) {
        n = p;
        p = p->parent;
    }
    return p;
}

// Simple 3-case remove (leaf, 1 child, 2 children)
bool removeNode(node **r, int x) {
    node *z = findNode(*r, x);
    if (z == NULL) return false;

    // Case 3: two children -> copy inorder successor, then delete successor
    if (z->left != NULL && z->right != NULL) {
        node *succ = z->right;
        while (succ->left != NULL) succ = succ->left;
        z->item = succ->item;
        z = succ; // succ has at most a right child (reduces to Case 1 or 2)
    }

    // Case 1 (0 children) or Case 2 (1 child)
    node *child = (z->left != NULL) ? z->left : z->right;
    if (child != NULL) child->parent = z->parent;

    if (z->parent == NULL) {
        *r = child;
    } else if (z->parent->left == z) {
        z->parent->left = child;
    } else {
        z->parent->right = child;
    }
    delete z;
    return true;
}

void destroyTree(node *n) {
    if (n == NULL) return;
    destroyTree(n->left);
    destroyTree(n->right);
    delete n;
}

int main() {
    node *tree = NULL;
    int vals[] = {50, 25, 36, 10, 80, 91, 84, 29};
    for (int i = 0; i < 8; i++) insert(&tree, vals[i]);

    assert(count(tree) == 8);
    assert(height(tree) == 3);
    assert(minimum(tree) == 10);
    assert(maximum(tree) == 91);
    assert(search(tree, 84) && rsearch(tree, 29) && !search(tree, 52));
    assert(successor(findNode(tree, 36))->item == 50);
    assert(successor(findNode(tree, 91)) == NULL);

    // Case 1 (leaf), Case 2 (1 child), Case 3 (2 children)
    assert(removeNode(&tree, 84));
    assert(removeNode(&tree, 80));
    rinsert(&tree, 60);
    rinsert(&tree, 55);
    assert(removeNode(&tree, 50));
    assert(!search(tree, 50) && search(tree, 55));

    cout << "Level order: ";
    levelOrder(tree);
    cout << "Inorder:     ";
    inOrder(tree);
    cout << "\nAll lecture-style BST assertions passed.\n";

    destroyTree(tree);
    return 0;
}
