#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

struct Node {
    int val;
    Node *left;
    Node *right;
    Node(int v) : val(v), left(NULL), right(NULL) {}
};

void insertBST(Node *&r, int x) {
    if (r == NULL) {
        r = new Node(x);
        return;
    }
    if (x < r->val) insertBST(r->left, x);
    else if (x > r->val) insertBST(r->right, x);
}

// O(1) auxiliary space Morris threaded inorder traversal (restores tree links).
vector<int> morrisInorder(Node *root) {
    vector<int> res;
    Node *cur = root;
    while (cur != NULL) {
        if (cur->left == NULL) {
            res.push_back(cur->val);
            cur = cur->right;
        } else {
            Node *pred = cur->left;
            while (pred->right != NULL && pred->right != cur) {
                pred = pred->right;
            }
            if (pred->right == NULL) {
                pred->right = cur;
                cur = cur->left;
            } else {
                pred->right = NULL;
                res.push_back(cur->val);
                cur = cur->right;
            }
        }
    }
    return res;
}

void destroyTree(Node *r) {
    if (r == NULL) return;
    destroyTree(r->left);
    destroyTree(r->right);
    delete r;
}

int main() {
    Node *r = NULL;
    int vals[] = {50, 25, 80, 10, 36, 60, 91, 29, 84};
    for (int v : vals) insertBST(r, v);

    vector<int> expected = {10, 25, 29, 36, 50, 60, 80, 84, 91};
    assert(morrisInorder(r) == expected);
    // Running twice proves temporary threads were completely removed:
    assert(morrisInorder(r) == expected);
    destroyTree(r);
    cout << "02-bst-morris-inorder passed\n";
    return 0;
}
