#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

template <typename BST>
int minAbsoluteDifferenceBST(BST &tree) {
    assert(tree.getSize() >= 2);
    vector<int> backup;
    bool hasPrev = false;
    int prev = 0;
    int best = INT_MAX;

    while (!tree.isEmpty()) {
        int curr = tree.getMin();
        tree.remove(curr);
        backup.push_back(curr);
        if (hasPrev) {
            int diff = curr - prev;
            if (diff < best) best = diff;
        }
        hasPrev = true;
        prev = curr;
    }

    for (int i = 0; i < (int)backup.size(); i++) {
        tree.insert(backup[i]);
    }
    return best;
}

template <typename BST>
void runAllTests() {
    BST t1;
    int a1[5] = {4, 2, 6, 1, 3};
    for (int i = 0; i < 5; i++) t1.insert(a1[i]);
    assert(minAbsoluteDifferenceBST(t1) == 1);
    assert(t1.getSize() == 5);

    BST t2;
    int a2[5] = {236, 104, 701, 227, 911};
    for (int i = 0; i < 5; i++) t2.insert(a2[i]);
    assert(minAbsoluteDifferenceBST(t2) == 9);
    assert(t2.getSize() == 5);

    // Sorted stress test: spacing of 3 except adjacent pair (300, 301)
    BST stress;
    for (int i = 1; i <= 150; i++) stress.insert(i * 3);
    stress.insert(301);
    assert(minAbsoluteDifferenceBST(stress) == 1);
    assert(stress.getSize() == 151);
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #02 LC #530 Min Absolute Diff in BST: ArrayBST & BalancedAVL passed\n";
    return 0;
}
