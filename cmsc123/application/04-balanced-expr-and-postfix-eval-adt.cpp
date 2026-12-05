#include <cassert>
#include <cctype>
#include <iostream>
#include <queue>
#include <stack>
#include <string>

using namespace std;

template <class T>
class StackADT {
private:
    stack<T> s;
public:
    void push(T x) { s.push(x); }
    void pop() { s.pop(); }
    T top() { return s.top(); }
    bool isEmpty() { return s.empty(); }
};

template <class T>
class QueueADT {
private:
    queue<T> q;
public:
    void enqueue(T x) { q.push(x); }
    void dequeue() { q.pop(); }
    T front() { return q.front(); }
    bool isEmpty() { return q.empty(); }
};

bool matches(char open, char close) {
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

void decCount(char c, int &openParen, int &openBrack, int &openCurly) {
    if (c == '(') openParen--;
    else if (c == '[') openBrack--;
    else if (c == '{') openCurly--;
}

bool hasMatch(char close, int openParen, int openBrack, int openCurly) {
    if (close == ')') return openParen > 0;
    if (close == ']') return openBrack > 0;
    if (close == '}') return openCurly > 0;
    return false;
}

// Modeled directly on CMSC 123 Exam 2A!
// Runs in strict O(n) time: tracking how many of each opener are on the stack
// lets us know in O(1) whether a matching opener exists deeper in the stack.
void markUnmatchedBraces(string &s) {
    StackADT<int> openIdx;
    int openParen = 0, openBrack = 0, openCurly = 0;

    for (int i = 0; i < (int)s.size(); i++) {
        char c = s[i];
        if (c == '(') {
            openIdx.push(i);
            openParen++;
        } else if (c == '[') {
            openIdx.push(i);
            openBrack++;
        } else if (c == '{') {
            openIdx.push(i);
            openCurly++;
        } else if (c == ')' || c == ']' || c == '}') {
            if (!hasMatch(c, openParen, openBrack, openCurly)) {
                // No matching opener anywhere on the stack -> this closer is unmatched
                s[i] = '#';
            } else {
                // Unwind any unclosed inner openers above the matching opener
                while (!openIdx.isEmpty() && !matches(s[openIdx.top()], c)) {
                    int bad = openIdx.top();
                    openIdx.pop();
                    decCount(s[bad], openParen, openBrack, openCurly);
                    s[bad] = '#';
                }
                if (!openIdx.isEmpty()) {
                    decCount(s[openIdx.top()], openParen, openBrack, openCurly);
                    openIdx.pop();
                }
            }
        }
    }
    while (!openIdx.isEmpty()) {
        s[openIdx.top()] = '#';
        openIdx.pop();
    }
}

int prec(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int evaluateInfixADT(string expr) {
    StackADT<char> ops;
    QueueADT<char> postfix;

    for (int i = 0; i < (int)expr.size(); i++) {
        char c = expr[i];
        if (c == ' ') continue;
        if (isdigit(c)) {
            postfix.enqueue(c);
        } else if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (!ops.isEmpty() && ops.top() != '(') {
                postfix.enqueue(ops.top());
                ops.pop();
            }
            if (!ops.isEmpty()) ops.pop();
        } else {
            while (!ops.isEmpty() && ops.top() != '(' && prec(ops.top()) >= prec(c)) {
                postfix.enqueue(ops.top());
                ops.pop();
            }
            ops.push(c);
        }
    }
    while (!ops.isEmpty()) {
        postfix.enqueue(ops.top());
        ops.pop();
    }

    StackADT<int> vals;
    while (!postfix.isEmpty()) {
        char tok = postfix.front();
        postfix.dequeue();
        if (isdigit(tok)) {
            vals.push(tok - '0');
        } else {
            int rhs = vals.top(); vals.pop();
            int lhs = vals.top(); vals.pop();
            if (tok == '+') vals.push(lhs + rhs);
            else if (tok == '-') vals.push(lhs - rhs);
            else if (tok == '*') vals.push(lhs * rhs);
            else vals.push(lhs / rhs);
        }
    }
    return vals.top();
}

int main() {
    // Exam 2A sample checks!
    string s1 = "[{(}]";
    markUnmatchedBraces(s1);
    assert(s1 == "[{#}]");

    string s2 = "((({}}";
    markUnmatchedBraces(s2);
    assert(s2 == "###{}#");

    string s3 = "{[()]}";
    markUnmatchedBraces(s3);
    assert(s3 == "{[()]}");

    // Infix evaluation via Stack + Queue ADTs: (2+3*4)+((5*2+1)*3) = 47
    assert(evaluateInfixADT("(2+3*4)+((5*2+1)*3)") == 47);

    cout << "Part 2.04 ADT Unmatched Braces & Infix Evaluator: passed\n";
    return 0;
}
