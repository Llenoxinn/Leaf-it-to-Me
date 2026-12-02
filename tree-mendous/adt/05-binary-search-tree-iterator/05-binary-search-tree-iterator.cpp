#include <cassert>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

template <typename BST>
class BlackBoxBSTIterator {
private:
    BST working;

public:
    BlackBoxBSTIterator(BST &src) {
        vector<int> backup;
        while (!src.isEmpty()) {
            int m = src.getMin();
            src.remove(m);
            backup.push_back(m);
            working.insert(m);
        }
        for (int i = 0; i < (int)backup.size(); i++) {
            src.insert(backup[i]);
        }
    }

    bool hasNext() {
        return !working.isEmpty();
    }

    int next() {
        assert(hasNext());
        int m = working.getMin();
        working.remove(m);
        return m;
    }
};

template <typename BST>
void runAllTests() {
    BST emptySrc;
    BlackBoxBSTIterator<BST> emptyIt(emptySrc);
    assert(!emptyIt.hasNext());

    BST src;
    int vals[5] = {7, 3, 15, 9, 20};
    for (int i = 0; i < 5; i++) src.insert(vals[i]);

    BlackBoxBSTIterator<BST> it(src);
    assert(src.getSize() == 5); // source tree preserved!
    int expected[5] = {3, 7, 9, 15, 20};
    for (int i = 0; i < 5; i++) {
        assert(it.hasNext());
        assert(it.next() == expected[i]);
    }
    assert(!it.hasNext());

    BST stress;
    for (int i = 1; i <= 200; i++) stress.insert(i * 2);
    BlackBoxBSTIterator<BST> stressIt(stress);
    for (int i = 1; i <= 200; i++) {
        assert(stressIt.hasNext());
        assert(stressIt.next() == i * 2);
    }
    assert(!stressIt.hasNext());
    assert(stress.getSize() == 200);
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #05 LC #173 BST Iterator: ArrayBST & BalancedAVL passed\n";
    return 0;
}
