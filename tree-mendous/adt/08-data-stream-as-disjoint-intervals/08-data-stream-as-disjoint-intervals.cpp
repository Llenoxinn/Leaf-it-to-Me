#include <cassert>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

template <typename BST>
class SummaryRanges {
private:
    BST nums;

public:
    void addNum(int value) {
        nums.insert(value);
    }

    int countUnique() {
        return nums.getSize();
    }

    vector<vector<int>> getIntervals() {
        vector<vector<int>> intervals;
        if (nums.isEmpty()) return intervals;

        vector<int> backup;
        int curStart = 0;
        int curEnd = 0;
        bool hasInterval = false;

        while (!nums.isEmpty()) {
            int x = nums.getMin();
            nums.remove(x);
            backup.push_back(x);
            if (!hasInterval) {
                curStart = x;
                curEnd = x;
                hasInterval = true;
            } else if (x == curEnd + 1) {
                curEnd = x;
            } else {
                intervals.push_back({curStart, curEnd});
                curStart = x;
                curEnd = x;
            }
        }
        intervals.push_back({curStart, curEnd});

        for (int i = 0; i < (int)backup.size(); i++) {
            nums.insert(backup[i]);
        }
        return intervals;
    }
};

template <typename BST>
void runAllTests() {
    SummaryRanges<BST> sr;
    assert(sr.getIntervals().empty());

    sr.addNum(1);
    vector<vector<int>> e1 = {{1, 1}};
    assert(sr.getIntervals() == e1);

    sr.addNum(3);
    sr.addNum(7);
    vector<vector<int>> e2 = {{1, 1}, {3, 3}, {7, 7}};
    assert(sr.getIntervals() == e2);

    sr.addNum(2); // bridges [1,1] and [3,3] -> [1,3]
    sr.addNum(2); // duplicate ignored
    vector<vector<int>> e3 = {{1, 3}, {7, 7}};
    assert(sr.getIntervals() == e3);

    sr.addNum(6);
    vector<vector<int>> e4 = {{1, 3}, {6, 7}};
    assert(sr.getIntervals() == e4);
    assert(sr.countUnique() == 5); // preserved!

    // Sorted bridge stress test: insert 2,4,...,200 then 1,3,...,199 -> single [1, 200]
    SummaryRanges<BST> stress;
    for (int i = 2; i <= 200; i += 2) stress.addNum(i);
    assert((int)stress.getIntervals().size() == 100);
    for (int i = 1; i <= 199; i += 2) stress.addNum(i);
    vector<vector<int>> expFull = {{1, 200}};
    assert(stress.getIntervals() == expFull);
    assert(stress.countUnique() == 200);
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #08 LC #352 Data Stream as Disjoint Intervals: ArrayBST & BalancedAVL passed\n";
    return 0;
}
