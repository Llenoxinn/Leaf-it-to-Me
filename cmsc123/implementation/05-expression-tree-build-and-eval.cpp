#include <cassert>
#include <iostream>
#include <string>

using namespace std;

class ExprNode {
public:
    string token;
    ExprNode *left, *right;
    ExprNode(string t) : token(t), left(NULL), right(NULL) {}
};

// Scan right-to-left for lowest-precedence operator so equal precedence evaluates left-to-right!
ExprNode *buildExprTree(string s) {
    int splitPos = -1;
    // Pass 1: rightmost '+' or '-'
    for (int i = (int)s.size() - 1; i >= 0; i--) {
        if (s[i] == '+' || s[i] == '-') {
            splitPos = i;
            break;
        }
    }
    // Pass 2: rightmost '*' or '/'
    if (splitPos == -1) {
        for (int i = (int)s.size() - 1; i >= 0; i--) {
            if (s[i] == '*' || s[i] == '/') {
                splitPos = i;
                break;
            }
        }
    }
    if (splitPos == -1) {
        return new ExprNode(s); // operand leaf
    }

    ExprNode *n = new ExprNode(string(1, s[splitPos]));
    n->left = buildExprTree(s.substr(0, splitPos));
    n->right = buildExprTree(s.substr(splitPos + 1));
    return n;
}

void toPrefix(ExprNode *n, string &out) {
    if (n == NULL) return;
    if (!out.empty()) out.push_back(' ');
    out += n->token;
    toPrefix(n->left, out);
    toPrefix(n->right, out);
}

void toPostfix(ExprNode *n, string &out) {
    if (n == NULL) return;
    toPostfix(n->left, out);
    toPostfix(n->right, out);
    if (!out.empty()) out.push_back(' ');
    out += n->token;
}

long long evalTree(ExprNode *n) {
    if (n->left == NULL && n->right == NULL) return stoll(n->token);
    long long lv = evalTree(n->left);
    long long rv = evalTree(n->right);
    if (n->token == "+") return lv + rv;
    if (n->token == "-") return lv - rv;
    if (n->token == "*") return lv * rv;
    return lv / rv;
}

void destroyTree(ExprNode *n) {
    if (n == NULL) return;
    destroyTree(n->left);
    destroyTree(n->right);
    delete n;
}

int main() {
    // Exact MP 10 sample cases!
    ExprNode *t1 = buildExprTree("100/2/5/5/2*100");
    string pre1, post1;
    toPrefix(t1, pre1);
    toPostfix(t1, post1);
    assert(pre1 == "* / / / / 100 2 5 5 2 100");
    assert(post1 == "100 2 / 5 / 5 / 2 / 100 *");
    assert(evalTree(t1) == 100);
    destroyTree(t1);

    ExprNode *t2 = buildExprTree("20*2+50");
    string pre2, post2;
    toPrefix(t2, pre2);
    toPostfix(t2, post2);
    assert(pre2 == "+ * 20 2 50");
    assert(post2 == "20 2 * 50 +");
    assert(evalTree(t2) == 90);
    destroyTree(t2);

    ExprNode *t3 = buildExprTree("1-2-3-4-5-6-7-8-9-10+55");
    assert(evalTree(t3) == 2);
    destroyTree(t3);

    cout << "Part 1.05 MP 10 Left-Associative Expression Tree: passed\n";
    return 0;
}
