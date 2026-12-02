#include <cassert>
#include <cstring>
#include <iostream>

using namespace std;

#define MAX_NODES 1024
#define MAX_BUF 8192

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

struct RawQueue {
    int data[MAX_NODES * 2];
    int head;
    int tail;
    int sz;

    void init() {
        head = 0;
        tail = 0;
        sz = 0;
    }

    bool empty() { return sz == 0; }

    void push(int x) {
        data[tail] = x;
        tail = (tail + 1) % (MAX_NODES * 2);
        sz++;
    }

    int pop() {
        int x = data[head];
        head = (head + 1) % (MAX_NODES * 2);
        sz--;
        return x;
    }
};

void appendChar(char buf[], int &pos, char c) {
    buf[pos++] = c;
    buf[pos] = '\0';
}

void appendIntToken(char buf[], int &pos, int v) {
    if (pos > 0) appendChar(buf, pos, ',');
    if (v == 0) {
        appendChar(buf, pos, '0');
        return;
    }
    long long x = v;
    if (x < 0) {
        appendChar(buf, pos, '-');
        x = -x;
    }
    char digits[24];
    int dLen = 0;
    while (x > 0) {
        digits[dLen++] = (char)('0' + (x % 10));
        x /= 10;
    }
    for (int i = dLen - 1; i >= 0; i--) {
        appendChar(buf, pos, digits[i]);
    }
}

void appendNullToken(char buf[], int &pos) {
    if (pos > 0) appendChar(buf, pos, ',');
    appendChar(buf, pos, '#');
}

bool readNextToken(char buf[], int &cursor, bool &isNull, int &outVal) {
    if (buf[cursor] == '\0') return false;
    if (buf[cursor] == ',') cursor++;
    if (buf[cursor] == '\0') return false;
    if (buf[cursor] == '#') {
        isNull = true;
        cursor++;
        return true;
    }
    isNull = false;
    int sign = 1;
    if (buf[cursor] == '-') {
        sign = -1;
        cursor++;
    }
    long long acc = 0;
    while (buf[cursor] >= '0' && buf[cursor] <= '9') {
        acc = acc * 10 + (buf[cursor] - '0');
        cursor++;
    }
    outVal = (int)(sign * acc);
    return true;
}

void serPre(RawTree &t, int u, char buf[], int &pos) {
    if (u == -1) {
        appendNullToken(buf, pos);
        return;
    }
    appendIntToken(buf, pos, t.val[u]);
    serPre(t, t.left[u], buf, pos);
    serPre(t, t.right[u], buf, pos);
}

int deserPre(RawTree &t, char buf[], int &cursor) {
    bool isNull = false;
    int v = 0;
    if (!readNextToken(buf, cursor, isNull, v) || isNull) return -1;
    int u = t.newNode(v);
    t.left[u] = deserPre(t, buf, cursor);
    t.right[u] = deserPre(t, buf, cursor);
    return u;
}

void serializeBFS(RawTree &t, int root, char buf[]) {
    int pos = 0;
    buf[0] = '\0';
    if (root == -1) {
        appendNullToken(buf, pos);
        return;
    }
    RawQueue q;
    q.init();
    q.push(root);
    while (!q.empty()) {
        int u = q.pop();
        if (u == -1) {
            appendNullToken(buf, pos);
        } else {
            appendIntToken(buf, pos, t.val[u]);
            q.push(t.left[u]);
            q.push(t.right[u]);
        }
    }
}

int deserializeBFS(RawTree &t, char buf[]) {
    int cursor = 0;
    bool isNull = false;
    int v = 0;
    if (!readNextToken(buf, cursor, isNull, v) || isNull) return -1;
    int root = t.newNode(v);
    RawQueue q;
    q.init();
    q.push(root);
    while (!q.empty()) {
        int parent = q.pop();
        if (!readNextToken(buf, cursor, isNull, v)) break;
        if (!isNull) {
            int l = t.newNode(v);
            t.left[parent] = l;
            q.push(l);
        }
        if (!readNextToken(buf, cursor, isNull, v)) break;
        if (!isNull) {
            int r = t.newNode(v);
            t.right[parent] = r;
            q.push(r);
        }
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

int main() {
    RawTree t;
    t.init();
    int n1 = t.newNode(1);
    int n2 = t.newNode(-25);
    int n3 = t.newNode(3);
    t.left[n1] = n2;
    t.right[n1] = n3;
    t.left[n3] = t.newNode(4);
    t.right[n3] = t.newNode(4);

    char bufPre[MAX_BUF];
    int pos = 0;
    bufPre[0] = '\0';
    serPre(t, n1, bufPre, pos);
    char expStr[] = "1,-25,#,#,3,4,#,#,4,#,#";
    assert(strcmp(bufPre, expStr) == 0);

    RawTree rebPre;
    rebPre.init();
    int cursor = 0;
    int rPre = deserPre(rebPre, bufPre, cursor);
    assert(isSame(t, n1, rebPre, rPre));

    char bufBfs[MAX_BUF];
    serializeBFS(t, n1, bufBfs);
    RawTree rebBfs;
    rebBfs.init();
    int rBfs = deserializeBFS(rebBfs, bufBfs);
    assert(isSame(t, n1, rebBfs, rBfs));

    cout << "LC #297 Serialize & Deserialize Binary Tree (raw array): passed\n";
    return 0;
}
