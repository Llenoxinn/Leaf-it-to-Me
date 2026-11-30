#include <cassert>
#include <cctype>
#include <iostream>
#include <stack>
#include <string>

using namespace std;

class ExprNode {
public:
    char token;
    ExprNode *left;
    ExprNode *right;

    ExprNode(char c) {
        token = c;
        left = right = NULL;
    }
};

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

// Shunting-yard conversion from infix to postfix (single-char operands)
string infixToPostfix(string infix) {
    stack<char> ops;
    string postfix;
    for (int i = 0; i < (int)infix.size(); i++) {
        char c = infix[i];
        if (c == ' ') continue;
        if (isalnum(c)) {
            postfix.push_back(c);
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.empty() && ops.top() != '(') {
                postfix.push_back(ops.top());
                ops.pop();
            }
            if (!ops.empty()) ops.pop();
        } else if (isOperator(c)) {
            while (!ops.empty() && isOperator(ops.top()) &&
                   precedence(ops.top()) >= precedence(c)) {
                postfix.push_back(ops.top());
                ops.pop();
            }
            ops.push(c);
        }
    }
    while (!ops.empty()) {
        postfix.push_back(ops.top());
        ops.pop();
    }
    return postfix;
}

ExprNode *buildFromPostfix(string postfix) {
    stack<ExprNode*> st;
    for (int i = 0; i < (int)postfix.size(); i++) {
        char c = postfix[i];
        if (c == ' ') continue;
        ExprNode *n = new ExprNode(c);
        if (isOperator(c)) {
            n->right = st.top(); st.pop();
            n->left = st.top(); st.pop();
        }
        st.push(n);
    }
    return st.empty() ? NULL : st.top();
}

void toPostfix(ExprNode *r, string &out) {
    if (r == NULL) return;
    toPostfix(r->left, out);
    toPostfix(r->right, out);
    out.push_back(r->token);
}

void toPrefix(ExprNode *r, string &out) {
    if (r == NULL) return;
    out.push_back(r->token);
    toPrefix(r->left, out);
    toPrefix(r->right, out);
}

void toInfix(ExprNode *r, string &out) {
    if (r == NULL) return;
    if (isOperator(r->token)) out.push_back('(');
    toInfix(r->left, out);
    out.push_back(r->token);
    toInfix(r->right, out);
    if (isOperator(r->token)) out.push_back(')');
}

// Postorder evaluation for single-digit operand expression trees
int evaluate(ExprNode *r) {
    if (r == NULL) return 0;
    if (!isOperator(r->token)) return r->token - '0';
    int lv = evaluate(r->left);
    int rv = evaluate(r->right);
    if (r->token == '+') return lv + rv;
    if (r->token == '-') return lv - rv;
    if (r->token == '*') return lv * rv;
    return lv / rv;
}

void destroyTree(ExprNode *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    // Exact lecture expression: (a+b*c)+((d*e+f)*g)
    string infix = "(a+b*c)+((d*e+f)*g)";
    string pf = infixToPostfix(infix);
    ExprNode *root = buildFromPostfix(pf);

    string postOut, preOut, inOut;
    toPostfix(root, postOut);
    toPrefix(root, preOut);
    toInfix(root, inOut);

    assert(pf == "abc*+de*f+g*+");
    assert(postOut == "abc*+de*f+g*+");
    assert(preOut == "++a*bc*+*defg");

    cout << "Infix input:   " << infix << "\n";
    cout << "Tree Postfix:  " << postOut << "\n";
    cout << "Tree Prefix:   " << preOut << "\n";
    cout << "Tree Infix:    " << inOut << "\n";
    destroyTree(root);

    // Numeric evaluation test: (2+3*4)+((5*2+1)*3) = 14 + 33 = 47
    ExprNode *numRoot = buildFromPostfix(infixToPostfix("(2+3*4)+((5*2+1)*3)"));
    int val = evaluate(numRoot);
    assert(val == 47);
    cout << "Evaluated (2+3*4)+((5*2+1)*3) = " << val << "\n";
    destroyTree(numRoot);

    cout << "All expression tree assertions passed.\n";
    return 0;
}
