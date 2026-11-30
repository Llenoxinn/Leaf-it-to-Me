#include <cassert>
#include <iostream>
#include <queue>
#include <stack>
#include <string>

using namespace std;

class CharNode {
public:
    char item;
    CharNode *left;
    CharNode *right;

    CharNode(char x) {
        item = x;
        left = right = NULL;
    }
};

// --- Recursive Traversals ---
void preOrderRec(CharNode *r, string &out) {
    if (r == NULL) return;
    out.push_back(r->item);
    preOrderRec(r->left, out);
    preOrderRec(r->right, out);
}

void inOrderRec(CharNode *r, string &out) {
    if (r == NULL) return;
    inOrderRec(r->left, out);
    out.push_back(r->item);
    inOrderRec(r->right, out);
}

void postOrderRec(CharNode *r, string &out) {
    if (r == NULL) return;
    postOrderRec(r->left, out);
    postOrderRec(r->right, out);
    out.push_back(r->item);
}

// --- Iterative Traversals (Explicit Stack / Queue) ---
string preOrderIter(CharNode *r) {
    string out;
    if (r == NULL) return out;
    stack<CharNode*> st;
    st.push(r);
    while (!st.empty()) {
        CharNode *curr = st.top();
        st.pop();
        out.push_back(curr->item);
        if (curr->right != NULL) st.push(curr->right);
        if (curr->left != NULL) st.push(curr->left);
    }
    return out;
}

string inOrderIter(CharNode *r) {
    string out;
    stack<CharNode*> st;
    CharNode *curr = r;
    while (curr != NULL || !st.empty()) {
        while (curr != NULL) {
            st.push(curr);
            curr = curr->left;
        }
        curr = st.top();
        st.pop();
        out.push_back(curr->item);
        curr = curr->right;
    }
    return out;
}

string postOrderIter(CharNode *r) {
    string out;
    if (r == NULL) return out;
    stack<CharNode*> st;
    CharNode *curr = r;
    CharNode *lastVisited = NULL;
    while (curr != NULL || !st.empty()) {
        if (curr != NULL) {
            st.push(curr);
            curr = curr->left;
        } else {
            CharNode *peek = st.top();
            if (peek->right != NULL && lastVisited != peek->right) {
                curr = peek->right;
            } else {
                out.push_back(peek->item);
                lastVisited = peek;
                st.pop();
            }
        }
    }
    return out;
}

string levelOrder(CharNode *r) {
    string out;
    if (r == NULL) return out;
    queue<CharNode*> q;
    q.push(r);
    while (!q.empty()) {
        CharNode *curr = q.front();
        q.pop();
        out.push_back(curr->item);
        if (curr->left != NULL) q.push(curr->left);
        if (curr->right != NULL) q.push(curr->right);
    }
    return out;
}

void destroyTree(CharNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    // Build exact lecture tree: A(D(H, I(P, _)), E(J(_, Q), L))
    CharNode *A = new CharNode('A');
    CharNode *D = new CharNode('D');
    CharNode *E = new CharNode('E');
    CharNode *H = new CharNode('H');
    CharNode *I = new CharNode('I');
    CharNode *J = new CharNode('J');
    CharNode *L = new CharNode('L');
    CharNode *P = new CharNode('P');
    CharNode *Q = new CharNode('Q');

    A->left = D;  A->right = E;
    D->left = H;  D->right = I;
    I->left = P;
    E->left = J;  E->right = L;
    J->right = Q;

    string pre, in, post;
    preOrderRec(A, pre);
    inOrderRec(A, in);
    postOrderRec(A, post);

    assert(pre == "ADHIPEJQL");
    assert(in == "HDPIAJQEL");
    assert(post == "HPIDQJLEA");
    assert(preOrderIter(A) == pre);
    assert(inOrderIter(A) == in);
    assert(postOrderIter(A) == post);
    assert(levelOrder(A) == "ADEHIJLPQ");

    cout << "Preorder:    " << pre << "\n";
    cout << "Inorder:     " << in << "\n";
    cout << "Postorder:   " << post << "\n";
    cout << "Level order: " << levelOrder(A) << "\n";
    cout << "All recursive and iterative traversal assertions passed.\n";

    destroyTree(A);
    return 0;
}
