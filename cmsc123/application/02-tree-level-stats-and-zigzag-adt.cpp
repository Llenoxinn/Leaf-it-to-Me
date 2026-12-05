#include <cassert>
#include <iostream>
#include <queue>
#include <stack>

using namespace std;

class TreeNode {
public:
    int item;
    TreeNode *left, *right;
    TreeNode(int x) : item(x), left(NULL), right(NULL) {}
};

template <class T>
class QueueADT {
private:
    queue<T> q;
public:
    void enqueue(T x) { q.push(x); }
    void dequeue() { q.pop(); }
    T front() { return q.front(); }
    bool isEmpty() { return q.empty(); }
    int getSize() { return (int)q.size(); }
};

template <class T>
class StackADT {
private:
    stack<T> s;
public:
    void push(T x) { s.push(x); }
    void pop() { s.pop(); }
    T top() { return s.top(); }
    bool isEmpty() { return s.empty(); }
};

void maxPerLevel(TreeNode *root, QueueADT<int> &out) {
    if (root == NULL) return;
    QueueADT<TreeNode*> q;
    q.enqueue(root);
    while (!q.isEmpty()) {
        int sz = q.getSize();
        int levelMax = q.front()->item;
        for (int i = 0; i < sz; i++) {
            TreeNode *curr = q.front();
            q.dequeue();
            if (curr->item > levelMax) levelMax = curr->item;
            if (curr->left != NULL) q.enqueue(curr->left);
            if (curr->right != NULL) q.enqueue(curr->right);
        }
        out.enqueue(levelMax);
    }
}

void zigzagOrder(TreeNode *root, QueueADT<int> &out) {
    if (root == NULL) return;
    QueueADT<TreeNode*> q;
    StackADT<int> rev;
    q.enqueue(root);
    bool leftToRight = true;

    while (!q.isEmpty()) {
        int sz = q.getSize();
        for (int i = 0; i < sz; i++) {
            TreeNode *curr = q.front();
            q.dequeue();
            if (leftToRight) out.enqueue(curr->item);
            else rev.push(curr->item);
            if (curr->left != NULL) q.enqueue(curr->left);
            if (curr->right != NULL) q.enqueue(curr->right);
        }
        while (!rev.isEmpty()) {
            out.enqueue(rev.top());
            rev.pop();
        }
        leftToRight = !leftToRight;
    }
}

void destroyTree(TreeNode *n) {
    if (n == NULL) return;
    destroyTree(n->left);
    destroyTree(n->right);
    delete n;
}

int main() {
    TreeNode *r = new TreeNode(10);
    r->left = new TreeNode(20);
    r->right = new TreeNode(30);
    r->left->left = new TreeNode(40);
    r->left->right = new TreeNode(50);
    r->right->left = new TreeNode(60);
    r->right->right = new TreeNode(70);

    QueueADT<int> maxOut, zigOut;
    maxPerLevel(r, maxOut);
    zigzagOrder(r, zigOut);

    int expMax[] = {10, 30, 70};
    assert(maxOut.getSize() == 3);
    for (int i = 0; i < 3; i++) {
        assert(maxOut.front() == expMax[i]);
        maxOut.dequeue();
    }

    int expZig[] = {10, 30, 20, 40, 50, 60, 70};
    assert(zigOut.getSize() == 7);
    for (int i = 0; i < 7; i++) {
        assert(zigOut.front() == expZig[i]);
        zigOut.dequeue();
    }

    cout << "Part 2.02 ADT Level Stats & Zigzag: passed\n";
    destroyTree(r);
    return 0;
}
