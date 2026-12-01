// Parenthesis-aware MP 10 Expression Tree builder and evaluator.
class ExprTree {
private:
    struct EN {
        string tok;
        EN *left;
        EN *right;
        EN(string t) : tok(t), left(NULL), right(NULL) {}
    };

    EN *root;

    string stripOuterParens(string s) {
        while (s.size() >= 2 && s[0] == '(' && s[s.size() - 1] == ')') {
            int depth = 0;
            bool wrapsAll = true;
            for (int i = 0; i < (int)s.size(); i++) {
                if (s[i] == '(') depth++;
                else if (s[i] == ')') depth--;
                if (depth == 0 && i < (int)s.size() - 1) {
                    wrapsAll = false;
                    break;
                }
            }
            if (!wrapsAll) break;
            s = s.substr(1, s.size() - 2);
        }
        return s;
    }

    EN *buildRec(string s) {
        s = stripOuterParens(s);
        int pos = -1;
        int depth = 0;
        for (int i = 0; i < (int)s.size(); i++) {
            if (s[i] == '(') depth++;
            else if (s[i] == ')') depth--;
            else if (depth == 0 && (s[i] == '+' || s[i] == '-')) pos = i;
        }
        if (pos == -1) {
            depth = 0;
            for (int i = 0; i < (int)s.size(); i++) {
                if (s[i] == '(') depth++;
                else if (s[i] == ')') depth--;
                else if (depth == 0 && (s[i] == '*' || s[i] == '/')) pos = i;
            }
        }
        if (pos == -1) return new EN(s);
        EN *n = new EN(string(1, s[pos]));
        n->left = buildRec(s.substr(0, pos));
        n->right = buildRec(s.substr(pos + 1));
        return n;
    }

    long evalRec(EN *n) {
        if (n == NULL) return 0;
        if (n->left == NULL && n->right == NULL) {
            long val = 0;
            for (int i = 0; i < (int)n->tok.size(); i++) {
                val = val * 10 + (n->tok[i] - '0');
            }
            return val;
        }
        long l = evalRec(n->left);
        long r = evalRec(n->right);
        if (n->tok == "+") return l + r;
        if (n->tok == "-") return l - r;
        if (n->tok == "*") return l * r;
        return l / r;
    }

    void preRec(EN *n, string &out) {
        if (n == NULL) return;
        if (!out.empty()) out += " ";
        out += n->tok;
        preRec(n->left, out);
        preRec(n->right, out);
    }

    void postRec(EN *n, string &out) {
        if (n == NULL) return;
        postRec(n->left, out);
        postRec(n->right, out);
        if (!out.empty()) out += " ";
        out += n->tok;
    }

    void destroyRec(EN *n) {
        if (n == NULL) return;
        destroyRec(n->left);
        destroyRec(n->right);
        delete n;
    }

public:
    ExprTree() : root(NULL) {}
    ~ExprTree() { destroyRec(root); root = NULL; }

    void parse(string expr) {
        destroyRec(root);
        root = buildRec(expr);
    }

    long eval() { return evalRec(root); }

    string prefix() {
        string out;
        preRec(root, out);
        return out;
    }

    string postfix() {
        string out;
        postRec(root, out);
        return out;
    }
};
