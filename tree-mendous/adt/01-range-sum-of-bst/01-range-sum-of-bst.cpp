#include <cassert>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

// Black-box consumer: touches ONLY public BST ADT operations
template <typename BST>
int rangeSumBST(BST &tree, int low, int high) {
    vector<int> backup;
    int total = 0;

    while (!tree.isEmpty()) {
        int m = tree.getMin();
        tree.remove(m);
        backup.push_back(m);
        if (m >= low && m <= high) total += m;
    }

    for (int i = 0; i < (int)backup.size(); i++) {
        tree.insert(backup[i]);
    }
    return total;
}

template <typename BST>
void runAllTests() {
    BST emptyTree;
    assert(rangeSumBST(emptyTree, 1, 10) == 0);
    assert(emptyTree.isEmpty());

    BST t;
    int vals[6] = {10, 5, 15, 3, 7, 18};
    for (int i = 0; i < 6; i++) t.insert(vals[i]);

    assert(rangeSumBST(t, 7, 15) == 32);
    assert(t.getSize() == 6); // non-destructive check!
    assert(rangeSumBST(t, 6, 10) == 17);
    assert(rangeSumBST(t, 100, 200) == 0);
    assert(t.getSize() == 6);

    // Adversarial sorted insertion stress test (200 sequential keys)
    BST stress;
    for (int i = 1; i <= 200; i++) stress.insert(i);
    assert(rangeSumBST(stress, 50, 100) == 3825);
    assert(stress.getSize() == 200);
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #01 LC #938 Range Sum of BST: ArrayBST & BalancedAVL passed\n";
    return 0;
}
