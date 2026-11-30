#include <cassert>
#include <iostream>
#include <queue>
#include <set>
#include <vector>

using namespace std;

// Black-box ADT wrappers exposing ONLY exam-table operations
class BSTADT {
private:
    set<int> data;
public:
    void insert(int x) { data.insert(x); }
    void remove(int x) { data.erase(x); }
    bool search(int x) { return data.find(x) != data.end(); }
    int minimum() { return *data.begin(); }
    int maximum() { return *data.rbegin(); }
    bool isEmpty() { return data.empty(); }
    int getSize() { return (int)data.size(); }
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

QueueADT extractInRange(BSTADT &tree, int lo, int hi) {
    QueueADT backup, result;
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
    return result;
}

int main() {
    QueueADT q;
    for (int x : {40, 10, 25, 10, 40, 5, 30}) q.enqueue(x);
    dedupSortQueue(q);

    vector<int> out;
    while (!q.isEmpty()) { out.push_back(q.front()); q.dequeue(); }
    vector<int> expected1 = {5, 10, 25, 30, 40};
    assert(out == expected1);

    BSTADT tree;
    for (int x : {50, 20, 70, 10, 30, 60, 80}) tree.insert(x);
    QueueADT rng = extractInRange(tree, 20, 65);
    assert(tree.getSize() == 7); // preserved!
    vector<int> out2;
    while (!rng.isEmpty()) { out2.push_back(rng.front()); rng.dequeue(); }
    vector<int> expected2 = {20, 30, 50, 60};
    assert(out2 == expected2);

    cout << "Part 2.01 ADT dedupSortQueue & extractInRange: passed\n";
    return 0;
}
