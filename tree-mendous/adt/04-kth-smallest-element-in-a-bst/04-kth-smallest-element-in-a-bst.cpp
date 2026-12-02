#include <cassert>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

template <typename BST>
int kthSmallestBST(BST &tree, int k) {
    assert(k >= 1 && k <= tree.getSize());
    vector<int> backup;
    int ans = -1;

    for (int step = 0; step < k; step++) {
        ans = tree.getMin();
        tree.remove(ans);
        backup.push_back(ans);
    }

    for (int i = 0; i < (int)backup.size(); i++) {
        tree.insert(backup[i]);
    }
    return ans;
}

template <typename BST>
void runAllTests() {
    BST t;
    int vals[6] = {5, 3, 6, 2, 4, 1};
    for (int i = 0; i < 6; i++) t.insert(vals[i]);

    assert(kthSmallestBST(t, 1) == 1);
    assert(kthSmallestBST(t, 3) == 3);
    assert(kthSmallestBST(t, 6) == 6);
    assert(t.getSize() == 6);

    BST stress;
    for (int i = 1; i <= 200; i++) stress.insert(i * 10);
    assert(kthSmallestBST(stress, 1) == 10);
    assert(kthSmallestBST(stress, 77) == 770);
    assert(kthSmallestBST(stress, 200) == 2000);
    assert(stress.getSize() == 200);
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #04 LC #230 Kth Smallest in a BST: ArrayBST & BalancedAVL passed\n";
    return 0;
}
