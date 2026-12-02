#include <cassert>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

template <typename BST>
vector<vector<int>> closestNodes(BST &tree, vector<int> &queries) {
    vector<vector<int>> ans;
    for (int i = 0; i < (int)queries.size(); i++) {
        int q = queries[i];
        int floorVal = -1;
        int ceilVal = -1;
        if (!tree.getFloor(q, floorVal)) floorVal = -1;
        if (!tree.getCeil(q, ceilVal)) ceilVal = -1;
        ans.push_back({floorVal, ceilVal});
    }
    return ans;
}

template <typename BST>
void runAllTests() {
    BST t;
    int vals[8] = {6, 2, 13, 1, 4, 9, 15, 14};
    for (int i = 0; i < 8; i++) t.insert(vals[i]);

    vector<int> q1 = {0, 2, 5, 16};
    vector<vector<int>> exp1 = {{-1, 1}, {2, 2}, {4, 6}, {15, -1}};
    assert(closestNodes(t, q1) == exp1);

    // Adversarial sorted insertion stress test (300 even keys: 2, 4, ..., 600)
    BST stress;
    for (int i = 1; i <= 300; i++) stress.insert(i * 2);
    vector<int> q2 = {1, 100, 101, 600, 601};
    vector<vector<int>> exp2 = {{-1, 2}, {100, 100}, {100, 102}, {600, 600}, {600, -1}};
    assert(closestNodes(stress, q2) == exp2);
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #06 LC #2476 Closest Nodes Queries: ArrayBST & BalancedAVL passed\n";
    return 0;
}
