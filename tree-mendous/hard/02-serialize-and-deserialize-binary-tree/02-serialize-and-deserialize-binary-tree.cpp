#include <cassert>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct TreeArena {
    vector<int> val;
    vector<int> left;
    vector<int> right;

    int newNode(int v) {
        int idx = (int)val.size();
        val.push_back(v);
        left.push_back(-1);
        right.push_back(-1);
        return idx;
    }
};

void appendToken(string &out, string tok) {
    if (!out.empty()) out.push_back(',');
    out += tok;
}

vector<string> splitComma(string data) {
    vector<string> tokens;
    string cur;
    for (int i = 0; i < (int)data.size(); i++) {
        if (data[i] == ',') {
            tokens.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(data[i]);
        }
    }
    if (!cur.empty()) tokens.push_back(cur);
    return tokens;
}

void serPreHelper(TreeArena &t, int u, string &out) {
    if (u == -1) {
        appendToken(out, "#");
        return;
    }
    appendToken(out, to_string(t.val[u]));
    serPreHelper(t, t.left[u], out);
    serPreHelper(t, t.right[u], out);
}

// Approach 1: Preorder Null-Sentinel DFS Codec — O(n) time, O(n) space
string serializePreorder(TreeArena &t, int root) {
    string out;
    serPreHelper(t, root, out);
    return out;
}

int deserPreHelper(TreeArena &t, vector<string> &tokens, int &idx) {
    if (idx >= (int)tokens.size() || tokens[idx] == "#") {
        idx++;
        return -1;
    }
    int u = t.newNode(stoi(tokens[idx++]));
    t.left[u] = deserPreHelper(t, tokens, idx);
    t.right[u] = deserPreHelper(t, tokens, idx);
    return u;
}

int deserializePreorder(TreeArena &t, string data) {
    vector<string> tokens = splitComma(data);
    int idx = 0;
    return deserPreHelper(t, tokens, idx);
}

// Approach 2: Iterative Level-Order BFS Codec — O(n) time, O(n) space (stack-safe)
string serializeBFS(TreeArena &t, int root) {
    if (root == -1) return "#";
    string out;
    queue<int> q;
    q.push(root);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == -1) {
            appendToken(out, "#");
        } else {
            appendToken(out, to_string(t.val[u]));
            q.push(t.left[u]);
            q.push(t.right[u]);
        }
    }
    return out;
}

int deserializeBFS(TreeArena &t, string data) {
    vector<string> tokens = splitComma(data);
    if (tokens.empty() || tokens[0] == "#") return -1;
    int root = t.newNode(stoi(tokens[0]));
    queue<int> q;
    q.push(root);
    int idx = 1;
    while (!q.empty() && idx < (int)tokens.size()) {
        int parent = q.front();
        q.pop();
        if (tokens[idx] != "#") {
            int l = t.newNode(stoi(tokens[idx]));
            t.left[parent] = l;
            q.push(l);
        }
        idx++;
        if (idx < (int)tokens.size() && tokens[idx] != "#") {
            int r = t.newNode(stoi(tokens[idx]));
            t.right[parent] = r;
            q.push(r);
        }
        idx++;
    }
    return root;
}

bool isSame(TreeArena &a, int p, TreeArena &b, int q) {
    if (p == -1 && q == -1) return true;
    if (p == -1 || q == -1) return false;
    return a.val[p] == b.val[q] &&
           isSame(a, a.left[p], b, b.left[q]) &&
           isSame(a, a.right[p], b, b.right[q]);
}

int main() {
    TreeArena t;
    int n1 = t.newNode(1);
    int n2 = t.newNode(-25);
    int n3 = t.newNode(3);
    int n4 = t.newNode(4);
    int n5 = t.newNode(4); // duplicate value!
    t.left[n1] = n2;
    t.right[n1] = n3;
    t.left[n3] = n4;
    t.right[n3] = n5;

    string encPre = serializePreorder(t, n1);
    assert(encPre == "1,-25,#,#,3,4,#,#,4,#,#");
    TreeArena rebPre;
    int rPre = deserializePreorder(rebPre, encPre);
    assert(isSame(t, n1, rebPre, rPre));

    string encBfs = serializeBFS(t, n1);
    TreeArena rebBfs;
    int rBfs = deserializeBFS(rebBfs, encBfs);
    assert(isSame(t, n1, rebBfs, rBfs));

    // Empty tree test
    TreeArena emptyTree;
    assert(deserializePreorder(emptyTree, serializePreorder(emptyTree, -1)) == -1);
    assert(deserializeBFS(emptyTree, serializeBFS(emptyTree, -1)) == -1);

    cout << "LC #297 Serialize & Deserialize Binary Tree: Preorder & BFS passed\n";
    return 0;
}
