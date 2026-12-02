#include <cassert>
#include <iostream>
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

void findSwappedDFS(TreeArena &t, int curr, int &prev, int &first, int &second) {
    if (curr == -1) return;
    findSwappedDFS(t, t.left[curr], prev, first, second);
    if (prev != -1 && t.val[prev] > t.val[curr]) {
        if (first == -1) first = prev;
        second = curr;
    }
    prev = curr;
    findSwappedDFS(t, t.right[curr], prev, first, second);
}

// Approach 1: Recursive Inorder Inversion Pair Detection — O(n) time, O(h) space
void recoverTreeDFS(TreeArena &t, int root) {
    int prev = -1, first = -1, second = -1;
    findSwappedDFS(t, root, prev, first, second);
    if (first != -1 && second != -1) {
        int tmp = t.val[first];
        t.val[first] = t.val[second];
        t.val[second] = tmp;
    }
}

// Approach 2 (Fastest O(1)-Space): Morris Inorder Recovery — O(n) time, O(1) aux space
void recoverTreeMorris(TreeArena &t, int root) {
    int curr = root;
    int prev = -1;
    int first = -1;
    int second = -1;

    while (curr != -1) {
        if (t.left[curr] == -1) {
            if (prev != -1 && t.val[prev] > t.val[curr]) {
                if (first == -1) first = prev;
                second = curr;
            }
            prev = curr;
            curr = t.right[curr];
        } else {
            int pred = t.left[curr];
            while (t.right[pred] != -1 && t.right[pred] != curr) {
                pred = t.right[pred];
            }
            if (t.right[pred] == -1) {
                t.right[pred] = curr;
                curr = t.left[curr];
            } else {
                t.right[pred] = -1;
                if (prev != -1 && t.val[prev] > t.val[curr]) {
                    if (first == -1) first = prev;
                    second = curr;
                }
                prev = curr;
                curr = t.right[curr];
            }
        }
    }

    if (first != -1 && second != -1) {
        int tmp = t.val[first];
        t.val[first] = t.val[second];
        t.val[second] = tmp;
    }
}

void inOrder(TreeArena &t, int u, vector<int> &out) {
    if (u == -1) return;
    inOrder(t, t.left[u], out);
    out.push_back(t.val[u]);
    inOrder(t, t.right[u], out);
}

int buildCase1(TreeArena &t) {
    // [1, 3, null, null, 2] -> inorder [3, 2, 1], recover -> [1, 2, 3]
    int n1 = t.newNode(1);
    int n3 = t.newNode(3);
    int n2 = t.newNode(2);
    t.left[n1] = n3;
    t.right[n3] = n2;
    return n1;
}

int buildCase2(TreeArena &t) {
    // [3, 1, 4, null, null, 2] -> inorder [1, 3, 2, 4], recover -> [1, 2, 3, 4]
    int n3 = t.newNode(3);
    int n1 = t.newNode(1);
    int n4 = t.newNode(4);
    int n2 = t.newNode(2);
    t.left[n3] = n1;
    t.right[n3] = n4;
    t.left[n4] = n2;
    return n3;
}

int main() {
    vector<int> exp1 = {1, 2, 3};
    vector<int> exp2 = {1, 2, 3, 4};

    TreeArena d1, d2;
    int r1 = buildCase1(d1);
    int r2 = buildCase2(d2);
    recoverTreeDFS(d1, r1);
    recoverTreeDFS(d2, r2);
    vector<int> o1, o2;
    inOrder(d1, r1, o1);
    inOrder(d2, r2, o2);
    assert(o1 == exp1 && o2 == exp2);

    TreeArena m1, m2;
    int rm1 = buildCase1(m1);
    int rm2 = buildCase2(m2);
    recoverTreeMorris(m1, rm1);
    recoverTreeMorris(m2, rm2);
    vector<int> om1, om2;
    inOrder(m1, rm1, om1);
    inOrder(m2, rm2, om2);
    assert(om1 == exp1 && om2 == exp2);

    cout << "LC #99 Recover Binary Search Tree: DFS & Morris passed\n";
    return 0;
}
