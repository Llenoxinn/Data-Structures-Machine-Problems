# Cheat Sheet 02 — Expression Trees (MP 10)

- **Leaves:** Operands (`long` digits, multi-digit safe via `val = val * 10 + (c - '0')`).
- **Internal Nodes:** Operators (`+`, `-`, `*`, `/`).
- **Traversal Outputs:** Preorder $\to$ Prefix; Inorder (with parens) $\to$ Infix; Postorder $\to$ Postfix + Evaluation.
- **MP 10 Split Rule (Unparenthesized & Parenthesized):**
  1. Strip outer balanced parentheses only when depth stays $> 0$ until the very last character.
  2. Scan at parenthesis depth `0` for the **rightmost** `+` or `-` (lowest precedence).
  3. Only if none exists at depth `0`, scan at depth `0` for the **rightmost** `*` or `/`.
  4. **Why rightmost?** Ensures left-associativity (`8-3-2 = (8-3)-2 = 3`, `48/6/2 = (48/6)/2 = 4`, `100/2/5/5/2*100 = 100`).
  5. **Why `long`?** `int` overflows; `double` prints `2.14748e+09`.
