#include <cassert>
#include <iostream>
#include <queue>

using namespace std;

// Black-box ADT wrappers exposing ONLY exam-table operations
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

    bool search(int x) {
        Node *curr = root;
        while (curr != NULL) {
            if (x == curr->item) return true;
            curr = (x < curr->item) ? curr->left : curr->right;
        }
        return false;
    }

    int minimum() {
        Node *curr = root;
        while (curr->left != NULL) curr = curr->left;
        return curr->item;
    }

    int maximum() {
        Node *curr = root;
        while (curr->right != NULL) curr = curr->right;
        return curr->item;
    }

    bool isEmpty() { return size == 0; }
    int getSize() { return size; }
};

class QueueADT {
private:
    queue<int> q;
public:
    void enqueue(int x) { q.push(x); }
    void dequeue() { q.pop(); }
    int front() { return q.front(); }
    bool isEmpty() { return q.empty(); }
    int getSize() { return (int)q.size(); }
};

// --- PART 2 ADT-ONLY SOLUTIONS ---
void dedupSortQueue(QueueADT &q) {
    BSTADT t;
    while (!q.isEmpty()) {
        int x = q.front();
        q.dequeue();
        if (!t.search(x)) t.insert(x);
    }
    while (!t.isEmpty()) {
        int m = t.minimum();
        t.remove(m);
        q.enqueue(m);
    }
}

void extractInRange(BSTADT &tree, int lo, int hi, QueueADT &result) {
    QueueADT backup;
    while (!tree.isEmpty()) {
        int m = tree.minimum();
        tree.remove(m);
        backup.enqueue(m);
        if (m >= lo && m <= hi) result.enqueue(m);
    }
    while (!backup.isEmpty()) {
        tree.insert(backup.front());
        backup.dequeue();
    }
}

int main() {
    QueueADT q;
    int input1[] = {40, 10, 25, 10, 40, 5, 30};
    for (int i = 0; i < 7; i++) q.enqueue(input1[i]);
    dedupSortQueue(q);

    int expected1[] = {5, 10, 25, 30, 40};
    assert(q.getSize() == 5);
    for (int i = 0; i < 5; i++) {
        assert(q.front() == expected1[i]);
        q.dequeue();
    }

    BSTADT tree;
    int input2[] = {50, 20, 70, 10, 30, 60, 80};
    for (int i = 0; i < 7; i++) tree.insert(input2[i]);
    QueueADT rng;
    extractInRange(tree, 20, 65, rng);
    assert(tree.getSize() == 7); // preserved!
    int expected2[] = {20, 30, 50, 60};
    assert(rng.getSize() == 4);
    for (int i = 0; i < 4; i++) {
        assert(rng.front() == expected2[i]);
        rng.dequeue();
    }

    cout << "Part 2.01 ADT dedupSortQueue & extractInRange: passed\n";
    return 0;
}
