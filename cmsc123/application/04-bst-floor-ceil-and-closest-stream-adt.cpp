#include <cassert>
#include <cmath>
#include <iostream>
#include <set>

using namespace std;

class OrderedBSTADT {
private:
    set<int> data;
public:
    void insert(int x) { data.insert(x); }
    void remove(int x) { data.erase(x); }
    bool search(int x) { return data.find(x) != data.end(); }
    bool hasSuccessor(int x) {
        auto it = data.find(x);
        if (it == data.end()) return false;
        ++it;
        return it != data.end();
    }
    int successor(int x) {
        auto it = data.find(x);
        ++it;
        return *it;
    }
    bool hasPredecessor(int x) {
        auto it = data.find(x);
        return it != data.end() && it != data.begin();
    }
    int predecessor(int x) {
        auto it = data.find(x);
        --it;
        return *it;
    }
    int getSize() { return (int)data.size(); }
};

bool findFloor(OrderedBSTADT &tree, int target, int &out) {
    if (tree.search(target)) { out = target; return true; }
    tree.insert(target);
    bool ok = tree.hasPredecessor(target);
    if (ok) out = tree.predecessor(target);
    tree.remove(target);
    return ok;
}

bool findCeil(OrderedBSTADT &tree, int target, int &out) {
    if (tree.search(target)) { out = target; return true; }
    tree.insert(target);
    bool ok = tree.hasSuccessor(target);
    if (ok) out = tree.successor(target);
    tree.remove(target);
    return ok;
}

int findClosest(OrderedBSTADT &tree, int target) {
    if (tree.search(target)) return target;
    int fl = 0, cl = 0;
    bool hasFl = findFloor(tree, target, fl);
    bool hasCl = findCeil(tree, target, cl);
    if (!hasFl) return cl;
    if (!hasCl) return fl;
    if (abs(target - fl) <= abs(cl - target)) return fl;
    return cl;
}

int main() {
    OrderedBSTADT bst;
    for (int x : {10, 25, 36, 50, 80, 91}) bst.insert(x);

    int fl = 0, cl = 0;
    assert(findFloor(bst, 40, fl) && fl == 36);
    assert(findCeil(bst, 40, cl) && cl == 50);
    assert(!findFloor(bst, 5, fl));
    assert(!findCeil(bst, 100, cl));

    assert(findClosest(bst, 40) == 36);
    assert(findClosest(bst, 43) == 36); // tie: |43-36|==7 == |50-43| -> smaller 36
    assert(findClosest(bst, 44) == 50);
    assert(findClosest(bst, 80) == 80);
    assert(bst.getSize() == 6); // untouched!

    cout << "Part 2.04 ADT Floor, Ceil & Closest: passed\n";
    return 0;
}
