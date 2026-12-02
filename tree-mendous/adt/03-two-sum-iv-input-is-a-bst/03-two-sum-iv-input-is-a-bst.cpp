#include <cassert>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

// Black-box two-pointer min/max squeeze with full tree restoration
template <typename BST>
bool twoSumBST(BST &tree, int k) {
    if (tree.getSize() < 2) return false;
    vector<int> backup;
    bool found = false;

    int lo = tree.getMin();
    tree.remove(lo);
    backup.push_back(lo);

    int hi = tree.getMax();
    tree.remove(hi);
    backup.push_back(hi);

    while (lo < hi) {
        long long sum = (long long)lo + hi;
        if (sum == k) {
            found = true;
            break;
        }
        if (sum < k) {
            if (tree.isEmpty()) break;
            lo = tree.getMin();
            tree.remove(lo);
            backup.push_back(lo);
        } else {
            if (tree.isEmpty()) break;
            hi = tree.getMax();
            tree.remove(hi);
            backup.push_back(hi);
        }
    }

    for (int i = 0; i < (int)backup.size(); i++) {
        tree.insert(backup[i]);
    }
    return found;
}

template <typename BST>
void runAllTests() {
    BST single;
    single.insert(5);
    assert(!twoSumBST(single, 10));
    assert(single.getSize() == 1);

    BST t;
    int vals[6] = {5, 3, 6, 2, 4, 7};
    for (int i = 0; i < 6; i++) t.insert(vals[i]);

    assert(twoSumBST(t, 9));
    assert(t.getSize() == 6);
    assert(twoSumBST(t, 10));
    assert(!twoSumBST(t, 28));
    assert(!twoSumBST(t, 14)); // cannot use 7 twice
    assert(t.getSize() == 6);

    BST stress;
    for (int i = 1; i <= 200; i++) stress.insert(i);
    assert(twoSumBST(stress, 399)); // 199 + 200
    assert(!twoSumBST(stress, 400));
    assert(stress.getSize() == 200);
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #03 LC #653 Two Sum IV (BST): ArrayBST & BalancedAVL passed\n";
    return 0;
}
