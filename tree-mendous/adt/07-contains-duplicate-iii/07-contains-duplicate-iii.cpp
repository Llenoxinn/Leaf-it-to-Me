#include <cassert>
#include <climits>
#include <iostream>
#include <vector>

#include "../tree_adt.hpp"

using namespace std;

template <typename BST>
bool containsNearbyAlmostDuplicate(vector<int> &nums, int indexDiff, int valueDiff) {
    if (indexDiff <= 0 || valueDiff < 0) return false;
    BST window;

    for (int i = 0; i < (int)nums.size(); i++) {
        long long lo = (long long)nums[i] - (long long)valueDiff;
        long long hi = (long long)nums[i] + (long long)valueDiff;

        if (lo <= INT_MAX) {
            int queryLo = (lo < INT_MIN) ? INT_MIN : (int)lo;
            int cand = 0;
            if (window.getCeil(queryLo, cand) && (long long)cand <= hi) {
                return true;
            }
        }
        window.insert(nums[i]);
        if (i >= indexDiff) {
            window.remove(nums[i - indexDiff]);
        }
    }
    return false;
}

template <typename BST>
void runAllTests() {
    vector<int> a1 = {1, 2, 3, 1};
    assert(containsNearbyAlmostDuplicate<BST>(a1, 3, 0));

    vector<int> a2 = {1, 5, 9, 1, 5, 9};
    assert(!containsNearbyAlmostDuplicate<BST>(a2, 2, 3));

    // Extreme INT_MIN / INT_MAX overflow safety check
    vector<int> a3 = {INT_MIN, INT_MAX};
    assert(!containsNearbyAlmostDuplicate<BST>(a3, 1, 1));

    vector<int> a4 = {INT_MAX - 1, INT_MAX};
    assert(containsNearbyAlmostDuplicate<BST>(a4, 1, 1));

    // indexDiff == 0 boundary
    vector<int> a5 = {1, 1};
    assert(!containsNearbyAlmostDuplicate<BST>(a5, 0, 0));

    // Sorted adversarial window test (250 sequential multiples of 5, valueDiff = 4 -> false; +1 match)
    vector<int> stress;
    for (int i = 1; i <= 250; i++) stress.push_back(i * 5);
    assert(!containsNearbyAlmostDuplicate<BST>(stress, 20, 4));
    stress.push_back(1254); // within 4 of 1250
    assert(containsNearbyAlmostDuplicate<BST>(stress, 20, 4));
}

int main() {
    runAllTests<ArrayBST>();
    runAllTests<BalancedAVL>();
    cout << "ADT #07 LC #220 Contains Duplicate III: ArrayBST & BalancedAVL passed\n";
    return 0;
}
