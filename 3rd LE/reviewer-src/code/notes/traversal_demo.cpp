// libs: listings/bintree_ops.cpp
struct CharBT {
    char ch;
    CharBT *left;
    CharBT *right;
    CharBT(char c) : ch(c), left(NULL), right(NULL) {}
};

void preChar(CharBT *r) {
    if (r == NULL) return;
    printf("%c ", r->ch);
    preChar(r->left);
    preChar(r->right);
}

void inChar(CharBT *r) {
    if (r == NULL) return;
    inChar(r->left);
    printf("%c ", r->ch);
    inChar(r->right);
}

void postChar(CharBT *r) {
    if (r == NULL) return;
    postChar(r->left);
    postChar(r->right);
    printf("%c ", r->ch);
}

void levelChar(CharBT *r) {
    if (r == NULL) return;
    queue<CharBT *> q;
    q.push(r);
    while (!q.empty()) {
        CharBT *c = q.front();
        q.pop();
        printf("%c ", c->ch);
        if (c->left != NULL) q.push(c->left);
        if (c->right != NULL) q.push(c->right);
    }
}

void freeChar(CharBT *r) {
    if (r == NULL) return;
    freeChar(r->left);
    freeChar(r->right);
    delete r;
}

int main() {
    CharBT *root = new CharBT('A');
    root->left = new CharBT('D');
    root->right = new CharBT('E');
    root->left->left = new CharBT('H');
    root->left->right = new CharBT('I');
    root->left->right->left = new CharBT('P');
    root->right->left = new CharBT('J');
    root->right->right = new CharBT('L');
    root->right->left->right = new CharBT('Q');

    printf("Preorder:    "); preChar(root);   printf("\n");
    printf("Inorder:     "); inChar(root);    printf("\n");
    printf("Postorder:   "); postChar(root);  printf("\n");
    printf("Level order: "); levelChar(root); printf("\n");
    freeChar(root);

    const char *exprs[2] = {"8+3*4-6/2", "24/4*3"};
    for (int i = 0; i < 2; i++) {
        ExprNode *e = exprBuild(exprs[i]);
        printf("Expr %s -> prefix: ", exprs[i]);
        exprPreOrder(e);
        printf("| postfix: ");
        exprPostOrder(e);
        printf("= %ld\n", exprEval(e));
        exprDestroy(e);
    }
    return 0;
}
