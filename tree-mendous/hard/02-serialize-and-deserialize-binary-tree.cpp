#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(NULL), right(NULL) {}
};

void serializeHelper(TreeNode *n, string &out) {
    if (!out.empty()) out.push_back(',');
    if (n == NULL) {
        out.push_back('#');
        return;
    }
    out += to_string(n->val);
    serializeHelper(n->left, out);
    serializeHelper(n->right, out);
}

string serialize(TreeNode *root) {
    string out;
    serializeHelper(root, out);
    return out;
}

TreeNode *deserializeHelper(vector<string> &tokens, int &idx) {
    if (idx >= (int)tokens.size() || tokens[idx] == "#") {
        idx++;
        return NULL;
    }
    TreeNode *n = new TreeNode(stoi(tokens[idx++]));
    n->left = deserializeHelper(tokens, idx);
    n->right = deserializeHelper(tokens, idx);
    return n;
}

TreeNode *deserialize(string data) {
    vector<string> tokens;
    stringstream ss(data);
    string item;
    while (getline(ss, item, ',')) tokens.push_back(item);
    int idx = 0;
    return deserializeHelper(tokens, idx);
}

bool isSame(TreeNode *a, TreeNode *b) {
    if (a == NULL && b == NULL) return true;
    if (a == NULL || b == NULL) return false;
    return a->val == b->val && isSame(a->left, b->left) && isSame(a->right, b->right);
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
    root->right->left = new TreeNode(4);
    root->right->right = new TreeNode(5);

    string encoded = serialize(root);
    assert(encoded == "1,2,#,#,3,4,#,#,5,#,#");
    TreeNode *rebuilt = deserialize(encoded);
    assert(isSame(root, rebuilt));

    TreeNode *emptyRebuilt = deserialize(serialize(NULL));
    assert(emptyRebuilt == NULL);

    cout << "LC #297 Serialize & Deserialize Binary Tree: passed\n";
    destroyTree(root);
    destroyTree(rebuilt);
    return 0;
}
