# Part 1 — 05. Left-Associative Expression Tree Builder & Evaluator (MP 10 Style)

- **Exam Style:** Part 1 — Implementation (directly models **MP 10** & lecture Expression Trees!)
- **Twists & Constraints:**
  1. Input is an arithmetic infix string with **multi-digit integers**, **NO parentheses**, and operators `+`, `-`, `*`, `/`.
  2. **Left-to-Right Associativity Twist:** `100/2/5/5/2*100` MUST evaluate `(((100/2)/5)/5)/2 * 100 = 100` — NOT right-to-left!
  3. Build the expression tree recursively, then print **prefix** (preorder), **postfix** (postorder), and **computed value** (postorder evaluation).

---

## The Key MP 10 Twist: Why Scanning **Right-to-Left** Gives Left-Associativity!

To make an operator execute **LAST** (sit at the root of the expression tree):
1. First scan **from RIGHT to LEFT** for the **last `+` or `-`** (lowest precedence).
2. If none exists, scan **from RIGHT to LEFT** for the **last `*` or `/`** (higher precedence).
3. Split `expr` at that operator index `pos`:
   - `root->left  = build(expr.substr(0, pos))`
   - `root->right = build(expr.substr(pos + 1))`
4. If no operator exists, `expr` is a multi-digit number leaf!

### Why Right-to-Left?
On `100/2/5`:
- Scanning **right-to-left** finds the **second `/`** as root $\rightarrow$ `left = (100/2)`, `right = 5`!
- Postorder evaluates `(100/2) = 50` FIRST, then `50 / 5 = 10`!
- Scanning left-to-right would wrongly compute `100 / (2 / 5)` (division by zero!)!

---

## Implementation
- **C++ Solution:** [05-expression-tree-build-and-eval.cpp](05-expression-tree-build-and-eval.cpp)
