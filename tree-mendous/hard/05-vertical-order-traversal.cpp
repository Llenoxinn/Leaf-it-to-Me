#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

struct Entry {
    int col, row, val;
};

bool compareEntry(Entry a, Entry b) {
    if (a.col != b.col) return a.col < b.col;
    if (a.row != b.row) return a.row < b.row;
    return a.val < b.val;
}

void collectCoords(TreeNode *n, int row, int col, vector<Entry> &entries) {
    if (n == NULL) return;
    entries.push_back({col, row, n->val});
    collectCoords(n->left, row + 1, col - 1, entries);
    collectCoords(n->right, row + 1, col + 1, entries);
}

vector<vector<int>> verticalTraversal(TreeNode *root) {
    vector<Entry> entries;
    collectCoords(root, 0, 0, entries);
    sort(entries.begin(), entries.end(), compareEntry);

    vector<vector<int>> result;
    for (int i = 0; i < (int)entries.size(); i++) {
        if (i == 0 || entries[i].col != entries[i - 1].col) {
            result.push_back({});
        }
        result.back().push_back(entries[i].val);
    }
    return result;
}

void destroyTree(TreeNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    TreeNode *root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(6);
    root->right->left = new TreeNode(5);
    root->right->right = new TreeNode(7);

    vector<vector<int>> res = verticalTraversal(root);
    vector<vector<int>> expected = {{4}, {2}, {1, 5, 6}, {3}, {7}};
    assert(res == expected);

    cout << "LC #987 Vertical Order Traversal: passed\n";
    destroyTree(root);
    return 0;
}
