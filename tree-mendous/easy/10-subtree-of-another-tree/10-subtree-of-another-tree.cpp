#include <cassert>
#include <iostream>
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

bool isSame(TreeArena &a, int p, TreeArena &b, int q) {
    if (p == -1 && q == -1) return true;
    if (p == -1 || q == -1) return false;
    return a.val[p] == b.val[q] &&
           isSame(a, a.left[p], b, b.left[q]) &&
           isSame(a, a.right[p], b, b.right[q]);
}

// Approach 1: Nested Structural DFS — O(m * n) worst-case time, O(h1 + h2) space
bool isSubtreeDFS(TreeArena &r, int u, TreeArena &s, int subRoot) {
    if (subRoot == -1) return true;
    if (u == -1) return false;
    if (r.val[u] == s.val[subRoot] && isSame(r, u, s, subRoot)) return true;
    return isSubtreeDFS(r, r.left[u], s, subRoot) ||
           isSubtreeDFS(r, r.right[u], s, subRoot);
}

void serializeDelimited(TreeArena &t, int u, string &out) {
    if (u == -1) {
        out += "#,";
        return;
    }
    out.push_back('^');
    out += to_string(t.val[u]);
    out.push_back(',');
    serializeDelimited(t, t.left[u], out);
    serializeDelimited(t, t.right[u], out);
}

bool kmpContains(string &text, string &pat) {
    int n = (int)text.size();
    int m = (int)pat.size();
    if (m == 0) return true;
    vector<int> lps(m, 0);
    for (int i = 1, len = 0; i < m; ) {
        if (pat[i] == pat[len]) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    for (int i = 0, j = 0; i < n; ) {
        if (text[i] == pat[j]) {
            i++;
            j++;
            if (j == m) return true;
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    return false;
}

// Approach 2 (Fastest Optimal): Delimited Preorder Serialization + KMP — O(m + n) time
bool isSubtreeKMP(TreeArena &r, int root, TreeArena &s, int subRoot) {
    if (subRoot == -1) return true;
    string text, pat;
    serializeDelimited(r, root, text);
    serializeDelimited(s, subRoot, pat);
    return kmpContains(text, pat);
}

int main() {
    TreeArena r1, s1;
    int r3 = r1.newNode(3);
    int r4 = r1.newNode(4);
    int r5 = r1.newNode(5);
    int r1n = r1.newNode(1);
    int r2n = r1.newNode(2);
    r1.left[r3] = r4; r1.right[r3] = r5;
    r1.left[r4] = r1n; r1.right[r4] = r2n;

    int s4 = s1.newNode(4);
    s1.left[s4] = s1.newNode(1);
    s1.right[s4] = s1.newNode(2);

    assert(isSubtreeDFS(r1, r3, s1, s4));
    assert(isSubtreeKMP(r1, r3, s1, s4));

    // Add child 0 to node 2 -> no longer an exact subtree
    r1.left[r2n] = r1.newNode(0);
    assert(!isSubtreeDFS(r1, r3, s1, s4));
    assert(!isSubtreeKMP(r1, r3, s1, s4));

    // Delimiter boundary trap: root=[12], subRoot=[2]
    TreeArena tr, ts;
    int r12 = tr.newNode(12);
    int s2 = ts.newNode(2);
    assert(!isSubtreeDFS(tr, r12, ts, s2));
    assert(!isSubtreeKMP(tr, r12, ts, s2));

    cout << "LC #572 Subtree of Another Tree: DFS & KMP passed\n";
    return 0;
}
