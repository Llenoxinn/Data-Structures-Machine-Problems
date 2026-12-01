#include <cassert>
#include <iostream>
#include <stack>
#include <vector>

using namespace std;

struct Node {
    int val;
    Node *left;
    Node *right;
    Node(int v) : val(v), left(NULL), right(NULL) {}
};

vector<int> iterPreorder(Node *root) {
    vector<int> out;
    if (root == NULL) return out;
    stack<Node *> st;
    st.push(root);
    while (!st.empty()) {
        Node *cur = st.top();
        st.pop();
        out.push_back(cur->val);
        if (cur->right != NULL) st.push(cur->right);
        if (cur->left != NULL) st.push(cur->left);
    }
    return out;
}

vector<int> iterInorder(Node *root) {
    vector<int> out;
    stack<Node *> st;
    Node *cur = root;
    while (cur != NULL || !st.empty()) {
        while (cur != NULL) {
            st.push(cur);
            cur = cur->left;
        }
        cur = st.top();
        st.pop();
        out.push_back(cur->val);
        cur = cur->right;
    }
    return out;
}

vector<int> iterPostorder(Node *root) {
    vector<int> out;
    stack<Node *> st;
    Node *cur = root;
    Node *lastVisited = NULL;
    while (cur != NULL || !st.empty()) {
        if (cur != NULL) {
            st.push(cur);
            cur = cur->left;
        } else {
            Node *peek = st.top();
            if (peek->right != NULL && lastVisited != peek->right) {
                cur = peek->right;
            } else {
                out.push_back(peek->val);
                lastVisited = peek;
                st.pop();
            }
        }
    }
    return out;
}

void destroyTree(Node *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    Node *r = new Node(1);
    r->left = new Node(2);
    r->right = new Node(3);
    r->left->left = new Node(4);
    r->left->right = new Node(5);
    r->right->right = new Node(6);

    vector<int> pre = {1, 2, 4, 5, 3, 6};
    vector<int> in  = {4, 2, 5, 1, 3, 6};
    vector<int> post = {4, 5, 2, 6, 3, 1};

    assert(iterPreorder(r) == pre);
    assert(iterInorder(r) == in);
    assert(iterPostorder(r) == post);
    destroyTree(r);
    cout << "01-tree-traversals-iter passed\n";
    return 0;
}
