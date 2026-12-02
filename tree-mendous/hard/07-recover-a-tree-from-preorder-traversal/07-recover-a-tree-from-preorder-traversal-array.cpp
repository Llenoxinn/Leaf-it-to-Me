#include <cassert>
#include <cstring>
#include <iostream>

using namespace std;

#define MAX_NODES 1024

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

int parseRec(RawTree &t, char s[], int len, int &pos, int expectedDepth) {
    if (pos >= len) return -1;
    int dashes = 0;
    while (pos + dashes < len && s[pos + dashes] == '-') dashes++;
    if (dashes != expectedDepth) return -1;

    pos += dashes;
    int num = 0;
    while (pos < len && s[pos] >= '0' && s[pos] <= '9') {
        num = num * 10 + (s[pos] - '0');
        pos++;
    }
    int u = t.newNode(num);
    t.left[u] = parseRec(t, s, len, pos, expectedDepth + 1);
    t.right[u] = parseRec(t, s, len, pos, expectedDepth + 1);
    return u;
}

int recoverPreorderRecursive(RawTree &t, char s[]) {
    int pos = 0;
    int len = (int)strlen(s);
    return parseRec(t, s, len, pos, 0);
}

int recoverPreorderStack(RawTree &t, char s[]) {
    int n = (int)strlen(s);
    if (n == 0) return -1;
    int st[MAX_NODES];
    int top = 0;
    int root = -1;
    int i = 0;

    while (i < n) {
        int depth = 0;
        while (i < n && s[i] == '-') {
            depth++;
            i++;
        }
        int num = 0;
        while (i < n && s[i] >= '0' && s[i] <= '9') {
            num = num * 10 + (s[i] - '0');
            i++;
        }
        int u = t.newNode(num);
        while (top > depth) top--;
        if (top > 0) {
            int p = st[top - 1];
            if (t.left[p] == -1) t.left[p] = u;
            else t.right[p] = u;
        } else {
            root = u;
        }
        st[top++] = u;
    }
    return root;
}

bool isSame(RawTree &a, int p, RawTree &b, int q) {
    if (p == -1 && q == -1) return true;
    if (p == -1 || q == -1) return false;
    return a.val[p] == b.val[q] &&
           isSame(a, a.left[p], b, b.left[q]) &&
           isSame(a, a.right[p], b, b.right[q]);
}

void inOrder(RawTree &t, int u, int out[], int &len) {
    if (u == -1) return;
    inOrder(t, t.left[u], out, len);
    out[len++] = t.val[u];
    inOrder(t, t.right[u], out, len);
}

int main() {
    char s1[] = "1-401--349---90--88";
    RawTree t1, t2;
    t1.init();
    t2.init();
    int r1 = recoverPreorderRecursive(t1, s1);
    int r2 = recoverPreorderStack(t2, s1);
    assert(isSame(t1, r1, t2, r2));

    int out[16];
    int outLen = 0;
    inOrder(t1, r1, out, outLen);
    int exp[5] = {90, 349, 401, 88, 1};
    assert(outLen == 5);
    for (int i = 0; i < 5; i++) assert(out[i] == exp[i]);

    cout << "LC #1028 Recover Tree From Preorder (raw array): passed\n";
    return 0;
}
