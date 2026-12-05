# Part 2 — 04. Balanced Braces, Infix-to-Postfix & Expression Evaluator (Stack + Queue ADTs)

- **Exam Style:** Part 2 — Application (bridges Exam 2A's unmatched-braces problem + lecture Expression Tree reading assignment!)
- **Allowed ADTs:** `Stack` (`push`, `pop`, `top`, `isEmpty`) + `Queue` (`enqueue`, `dequeue`, `front`, `isEmpty`).

---

## Problem Statement

1. **`void markUnmatchedBraces(string &s)`** *(modeled directly on CMSC 123 Exam 2A!)*: Replace every unmatched brace in `s` among `()[]{}` with `'#'` in-place using ONLY a `Stack` ADT.
   - Exam samples:
     - `"[{(}]"` $\rightarrow$ `"[{#}]"` (`(` is unclosed inside `{...}`, while `{}` and `[]` still match!)
     - `"((({}}"` $\rightarrow$ `"###{}#"`
     - `"{[()]}"` $\rightarrow$ `"{[()]}"`
2. **`int evaluateInfixADT(string expr)`**: Convert a parenthesized single-digit infix expression to postfix using a `Stack` + `Queue` ADT, then evaluate the postfix `Queue` with a `Stack` ADT!

---

## Thinking Process for Unmatched Braces (`markUnmatchedBraces`)

> **Exam 2A Trap!** If you only check `matches(s[st.top()], c)` and otherwise mark `s[i] = '#'`, then on `"[{(}]"` when `}` arrives while `(` is on top of `{`, you would wrongly mark `}` as `#` and then fail to match `[` and `]` too (producing `"#####"` instead of `"[{#}]"`!).

**The $O(n)$ fix:**
- Push the **index** of every opening brace `(`, `[`, `{` onto a `Stack<int>`, and keep 3 counters (`openParen`, `openBrack`, `openCurly`) tracking how many of each opener are currently on the stack.
- When seeing a closing brace `)`, `]`, `}`:
  - If the corresponding opener counter is **`0`** (no matching opener exists anywhere on the stack): mark `s[i] = '#'` immediately!
  - If the corresponding opener counter is **`> 0`**: pop and mark `'#'` any unclosed inner openers sitting above the matching opener, then pop the matching opener itself!
- After the loop finishes, **every index still left in `st`** is an unmatched opening brace $\rightarrow$ pop each index `idx` and set `s[idx] = '#'`!
- **Time:** $O(n)$ — each character index is pushed once and popped at most once!
- **Space:** $O(n)$ for the index stack.

---

## Implementation
- **C++ Solution:** [04-balanced-expr-and-postfix-eval-adt.cpp](04-balanced-expr-and-postfix-eval-adt.cpp)
