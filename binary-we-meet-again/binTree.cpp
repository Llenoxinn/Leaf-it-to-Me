#include <cassert>
#include <iostream>
#include <queue>

using namespace std;

class Node {
public:
    int item;
    Node *left;
    Node *right;
    Node *parent;

    Node(int x) {
        item = x;
        left = right = parent = NULL;
    }
};

void preOrder(Node *r) {
    if (r != NULL) {
        cout << r->item << " ";
        preOrder(r->left);
        preOrder(r->right);
    }
}

void inOrder(Node *r) {
    if (r != NULL) {
        inOrder(r->left);
        cout << r->item << " ";
        inOrder(r->right);
    }
}

void postOrder(Node *r) {
    if (r != NULL) {
        postOrder(r->left);
        postOrder(r->right);
        cout << r->item << " ";
    }
}

void levelOrder(Node *r) {
    if (r == NULL) return;
    queue<Node*> q;
    q.push(r);
    while (!q.empty()) {
        Node *d = q.front();
        q.pop();
        cout << d->item << " ";
        if (d->left != NULL) q.push(d->left);
        if (d->right != NULL) q.push(d->right);
    }
    cout << "\n";
}

// Level-order (complete binary tree) insertion matching lecture binTree.cpp
void insert(Node **r, int x) {
    Node *n = new Node(x);
    if (*r == NULL) {
        *r = n;
        return;
    }
    queue<Node*> q;
    q.push(*r);
    while (!q.empty()) {
        Node *d = q.front();
        q.pop();
        if (d->left == NULL) {
            d->left = n;
            n->parent = d;
            return;
        }
        q.push(d->left);

        if (d->right == NULL) {
            d->right = n;
            n->parent = d;
            return;
        }
        q.push(d->right);
    }
}

// Lecture quiz: count nodes in (sub)tree rooted at n
int count(Node *n) {
    if (n == NULL) return 0;
    return 1 + count(n->left) + count(n->right);
}

int countLeaves(Node *n) {
    if (n == NULL) return 0;
    if (n->left == NULL && n->right == NULL) return 1;
    return countLeaves(n->left) + countLeaves(n->right);
}

int height(Node *n) {
    if (n == NULL) return -1;
    int lh = height(n->left);
    int rh = height(n->right);
    return 1 + (lh > rh ? lh : rh);
}

void destroyTree(Node *n) {
    if (n == NULL) return;
    destroyTree(n->left);
    destroyTree(n->right);
    delete n;
}

int main() {
    Node *tree = NULL;
    assert(count(tree) == 0);
    assert(height(tree) == -1);

    for (int i = 0; i < 5; i++) {
        insert(&tree, i);
        assert(count(tree) == i + 1);
    }

    assert(count(tree) == 5);
    assert(countLeaves(tree) == 3);
    assert(height(tree) == 2);
    assert(tree->left->parent == tree);
    assert(tree->left->right->item == 4);
    assert(tree->left->right->parent == tree->left);

    cout << "Level order: ";
    levelOrder(tree);
    cout << "Preorder:    ";
    preOrder(tree);
    cout << "\nInorder:     ";
    inOrder(tree);
    cout << "\nPostorder:   ";
    postOrder(tree);
    cout << "\nAll binary tree assertions passed.\n";

    destroyTree(tree);
    return 0;
}
