#include <cassert>
#include <iostream>
#include <queue>
#include <set>

using namespace std;

class BSTADT {
private:
    set<int> data;
public:
    void insert(int x) { data.insert(x); }
    void remove(int x) { data.erase(x); }
    bool search(int x) { return data.find(x) != data.end(); }
    int minimum() { return *data.begin(); }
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
};

bool areEqualSets(BSTADT &a, BSTADT &b) {
    if (a.getSize() != b.getSize()) return false;
    QueueADT backup;
    bool eq = true;
    while (!a.isEmpty()) {
        int m = a.minimum();
        a.remove(m);
        backup.enqueue(m);
        if (!b.search(m)) eq = false;
    }
    while (!backup.isEmpty()) {
        a.insert(backup.front());
        backup.dequeue();
    }
    return eq;
}

BSTADT intersection(BSTADT &a, BSTADT &b) {
    BSTADT res;
    QueueADT backup;
    while (!a.isEmpty()) {
        int m = a.minimum();
        a.remove(m);
        backup.enqueue(m);
        if (b.search(m)) res.insert(m);
    }
    while (!backup.isEmpty()) {
        a.insert(backup.front());
        backup.dequeue();
    }
    return res;
}

BSTADT setDifference(BSTADT &a, BSTADT &b) {
    BSTADT res;
    QueueADT backup;
    while (!a.isEmpty()) {
        int m = a.minimum();
        a.remove(m);
        backup.enqueue(m);
        if (!b.search(m)) res.insert(m);
    }
    while (!backup.isEmpty()) {
        a.insert(backup.front());
        backup.dequeue();
    }
    return res;
}

int main() {
    BSTADT a, b, c;
    for (int x : {20, 10, 30, 40}) a.insert(x);
    for (int x : {40, 30, 20, 10}) b.insert(x);
    for (int x : {30, 40, 50}) c.insert(x);

    assert(areEqualSets(a, b));
    assert(!areEqualSets(a, c));
    assert(a.getSize() == 4);

    BSTADT inter = intersection(a, c);
    assert(inter.getSize() == 2 && inter.search(30) && inter.search(40));

    BSTADT diff = setDifference(a, c);
    assert(diff.getSize() == 2 && diff.search(10) && diff.search(20));

    cout << "Part 2.02 ADT BST set operations: passed\n";
    return 0;
}
