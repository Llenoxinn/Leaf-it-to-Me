#include <cassert>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

class ListADT {
private:
    vector<int> v;
public:
    void push_back(int x) { v.push_back(x); }
    int getItem(int pos) { return v[pos]; }
    int getSize() { return (int)v.size(); }
};

class BSTADT {
private:
    class Node {
    public:
        int item;
        Node *left, *right;
        Node(int x) : item(x), left(NULL), right(NULL) {}
    };

    Node *root;
    int size;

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
        if (x < prev->item) prev->left = n;
        else prev->right = n;
        size++;
    }

    void remove(int x) {
        Node *curr = root, *prev = NULL;
        while (curr != NULL && curr->item != x) {
            prev = curr;
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        if (curr == NULL) return;
        if (curr->left != NULL && curr->right != NULL) {
            Node *succParent = curr;
            Node *succ = curr->right;
            while (succ->left != NULL) {
                succParent = succ;
                succ = succ->left;
            }
            curr->item = succ->item;
            prev = succParent;
            curr = succ;
        }
        Node *child = (curr->left != NULL) ? curr->left : curr->right;
        if (prev == NULL) root = child;
        else if (prev->left == curr) prev->left = child;
        else prev->right = child;
        delete curr;
        size--;
    }

    int minimum() {
        Node *curr = root;
        while (curr->left != NULL) curr = curr->left;
        return curr->item;
    }

    bool isEmpty() { return size == 0; }
};

class QueueADT {
private:
    queue<int> q;
public:
    void enqueue(int x) { q.push(x); }
    void dequeue() { q.pop(); }
    int front() { return q.front(); }
    bool isEmpty() { return q.empty(); }
};

void kSmallestUnique(ListADT &items, int k, QueueADT &out) {
    BSTADT tree;
    int n = items.getSize();
    for (int i = 0; i < n; i++) {
        tree.insert(items.getItem(i));
    }
    int taken = 0;
    while (!tree.isEmpty() && taken < k) {
        int m = tree.minimum();
        tree.remove(m);
        out.enqueue(m);
        taken++;
    }
}

int main() {
    ListADT items;
    int vals[] = {42, 7, 15, 7, 99, 3, 15, 1};
    for (int i = 0; i < 8; i++) items.push_back(vals[i]);

    QueueADT res;
    kSmallestUnique(items, 4, res);

    int expected[] = {1, 3, 7, 15};
    for (int i = 0; i < 4; i++) {
        assert(!res.isEmpty());
        assert(res.front() == expected[i]);
        res.dequeue();
    }
    assert(res.isEmpty());
    assert(items.getSize() == 8); // input list unmodified

    cout << "Part 2.05 Exam 2C Complexity Showdown (kSmallestUnique): passed\n";
    return 0;
}
