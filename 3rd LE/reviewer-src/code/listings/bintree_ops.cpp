struct ExprNode {
    string item;
    ExprNode *left;
    ExprNode *right;

    ExprNode(string tok) {
        item = tok;
        left = NULL;
        right = NULL;
    }
};

ExprNode *exprBuild(string str) {
    int pos = -1;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '+' || str[i] == '-') pos = i;
    }
    if (pos == -1) {
        for (int i = 0; str[i] != '\0'; i++) {
            if (str[i] == '*' || str[i] == '/') pos = i;
        }
    }
    if (pos == -1) {
        return new ExprNode(str);
    }
    string op(1, str[pos]);
    ExprNode *node = new ExprNode(op);
    node->left = exprBuild(str.substr(0, pos));
    node->right = exprBuild(str.substr(pos + 1));
    return node;
}

void exprPreOrder(ExprNode *r) {
    if (r == NULL) return;
    cout << r->item << " ";
    exprPreOrder(r->left);
    exprPreOrder(r->right);
}

void exprPostOrder(ExprNode *r) {
    if (r == NULL) return;
    exprPostOrder(r->left);
    exprPostOrder(r->right);
    cout << r->item << " ";
}

long exprEval(ExprNode *r) {
    if (r == NULL) return 0;
    if (r->left == NULL && r->right == NULL) {
        long val = 0;
        for (int i = 0; r->item[i] != '\0'; i++) {
            val = val * 10 + (r->item[i] - '0');
        }
        return val;
    }
    long lhs = exprEval(r->left);
    long rhs = exprEval(r->right);
    if (r->item == "+") return lhs + rhs;
    if (r->item == "-") return lhs - rhs;
    if (r->item == "*") return lhs * rhs;
    return lhs / rhs;
}

void exprDestroy(ExprNode *r) {
    if (r == NULL) return;
    exprDestroy(r->left);
    exprDestroy(r->right);
    delete r;
}
