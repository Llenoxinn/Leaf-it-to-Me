#include <cassert>
#include <iostream>
#include <queue>
#include <set>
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

class OrderedSetADT {
private:
    set<int> s;
public:
    void insert(int x) { s.insert(x); }
    void remove(int x) { s.erase(x); }
    int minimum() { return *s.begin(); }
    bool isEmpty() { return s.empty(); }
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

QueueADT kSmallestUnique(ListADT &items, int k) {
    OrderedSetADT os;
    int n = items.getSize();
    for (int i = 0; i < n; i++) {
        os.insert(items.getItem(i));
    }
    QueueADT out;
    int taken = 0;
    while (!os.isEmpty() && taken < k) {
        int m = os.minimum();
        os.remove(m);
        out.enqueue(m);
        taken++;
    }
    return out;
}

int main() {
    ListADT items;
    for (int x : {42, 7, 15, 7, 99, 3, 15, 1}) items.push_back(x);

    QueueADT res = kSmallestUnique(items, 4);
    vector<int> got;
    while (!res.isEmpty()) { got.push_back(res.front()); res.dequeue(); }

    vector<int> expected = {1, 3, 7, 15};
    assert(got == expected);
    assert(items.getSize() == 8); // input list unmodified

    cout << "Part 2.06 Exam 2C Complexity Showdown (kSmallestUnique): passed\n";
    return 0;
}
