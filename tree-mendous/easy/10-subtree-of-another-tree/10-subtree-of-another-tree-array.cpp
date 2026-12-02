#include <cassert>
#include <iostream>

using namespace std;

#define MAX_NODES 512
#define MAX_TOKS 1024

struct RawTree {
    int val[MAX_NODES];
    int left[MAX_NODES];
    int right[MAX_NODES];
    int count;

    void init() { count = 0; }

    int newNode(int v) {
        int idx = count++;
        val[idx] = v;
        left[idx] = -1;
        right[idx] = -1;
        return idx;
    }
};

struct Tok {
    bool isNull;
    int val;
};

bool tokEqual(Tok a, Tok b) {
    if (a.isNull != b.isNull) return false;
    return a.isNull ? true : (a.val == b.val);
}

bool isSame(RawTree &a, int p, RawTree &b, int q) {
    if (p == -1 && q == -1) return true;
    if (p == -1 || q == -1) return false;
    return a.val[p] == b.val[q] &&
           isSame(a, a.left[p], b, b.left[q]) &&
           isSame(a, a.right[p], b, b.right[q]);
}

bool isSubtreeDFS(RawTree &r, int u, RawTree &s, int subRoot) {
    if (subRoot == -1) return true;
    if (u == -1) return false;
    if (r.val[u] == s.val[subRoot] && isSame(r, u, s, subRoot)) return true;
    return isSubtreeDFS(r, r.left[u], s, subRoot) ||
           isSubtreeDFS(r, r.right[u], s, subRoot);
}

void serializeToks(RawTree &t, int u, Tok out[], int &len) {
    if (u == -1) {
        out[len++] = {true, 0};
        return;
    }
    out[len++] = {false, t.val[u]};
    serializeToks(t, t.left[u], out, len);
    serializeToks(t, t.right[u], out, len);
}

bool isSubtreeKMP(RawTree &r, int root, RawTree &s, int subRoot) {
    if (subRoot == -1) return true;
    Tok text[MAX_TOKS], pat[MAX_TOKS];
    int n = 0, m = 0;
    serializeToks(r, root, text, n);
    serializeToks(s, subRoot, pat, m);

    int lps[MAX_TOKS];
    lps[0] = 0;
    for (int i = 1, len = 0; i < m; ) {
        if (tokEqual(pat[i], pat[len])) {
            lps[i++] = ++len;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i++] = 0;
        }
    }
    for (int i = 0, j = 0; i < n; ) {
        if (tokEqual(text[i], pat[j])) {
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

int main() {
    RawTree r1, s1;
    r1.init();
    s1.init();
    int r3 = r1.newNode(3), r4 = r1.newNode(4), r5 = r1.newNode(5);
    int r2n = r1.newNode(2);
    r1.left[r3] = r4; r1.right[r3] = r5;
    r1.left[r4] = r1.newNode(1); r1.right[r4] = r2n;

    int s4 = s1.newNode(4);
    s1.left[s4] = s1.newNode(1);
    s1.right[s4] = s1.newNode(2);

    assert(isSubtreeDFS(r1, r3, s1, s4));
    assert(isSubtreeKMP(r1, r3, s1, s4));

    r1.left[r2n] = r1.newNode(0);
    assert(!isSubtreeDFS(r1, r3, s1, s4));
    assert(!isSubtreeKMP(r1, r3, s1, s4));

    RawTree tr, ts;
    tr.init(); ts.init();
    int r12 = tr.newNode(12), s2 = ts.newNode(2);
    assert(!isSubtreeDFS(tr, r12, ts, s2));
    assert(!isSubtreeKMP(tr, r12, ts, s2));

    cout << "LC #572 Subtree of Another Tree (raw array): passed\n";
    return 0;
}
