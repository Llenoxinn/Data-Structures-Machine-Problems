// libs: listings/bintree_ops.cpp
ExprNode *buildWrongLeftmost(string s) {
    int pos = -1;
    for (int i = 0; s[i] != '\0'; i++) {
        if (s[i] == '+' || s[i] == '-') { pos = i; break; }
    }
    if (pos == -1) {
        for (int i = 0; s[i] != '\0'; i++) {
            if (s[i] == '*' || s[i] == '/') { pos = i; break; }
        }
    }
    if (pos == -1) return new ExprNode(s);
    ExprNode *n = new ExprNode(string(1, s[pos]));
    n->left = buildWrongLeftmost(s.substr(0, pos));
    n->right = buildWrongLeftmost(s.substr(pos + 1));
    return n;
}

int main() {
    const char *tests[2] = {"8-3-2", "100/2/5/5/2*100"};
    for (int i = 0; i < 2; i++) {
        ExprNode *rightmost = exprBuild(tests[i]);
        ExprNode *leftmost = buildWrongLeftmost(tests[i]);
        printf("%s -> R(post: ", tests[i]);
        exprPostOrder(rightmost);
        printf("= %ld) | L(post: ", exprEval(rightmost));
        exprPostOrder(leftmost);
        printf("= %ld)\n", exprEval(leftmost));
        exprDestroy(rightmost);
        exprDestroy(leftmost);
    }
    return 0;
}
