#include <iostream>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;
};

Node* newNode(int value) {
    Node* n = new Node;
    n->data = value;
    n->height = 1;
    n->left = NULL;
    n->right = NULL;
    return n;
}

int height(Node* n) {
    if (n == NULL) return 0;
    return n->height;
}

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

int getBalance(Node* n) {
    if (n == NULL) return 0;
    return height(n->left) - height(n->right);
}

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

void preorder(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}

Node* insert(Node* root, int value) {
    if (root == NULL) return newNode(value);
    if (value < root->data) root->left = insert(root->left, value);
    else if (value > root->data) root->right = insert(root->right, value);
    else return root;

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && value < root->left->data) {
        cout << "  Left-Left imbalance at " << root->data << " -> rightRotate" << endl;
        return rightRotate(root);
    }
    if (balance < -1 && value > root->right->data) {
        cout << "  Right-Right imbalance at " << root->data << " -> leftRotate" << endl;
        return leftRotate(root);
    }
    return root;
}

void testSequence(int values[], int n) {
    Node* root = NULL;
    cout << "Inserting:";
    for (int i = 0; i < n; i++) cout << " " << values[i];
    cout << endl;
    for (int i = 0; i < n; i++) root = insert(root, values[i]);
    cout << "Root: " << root->data << " | Left: " << root->left->data
         << " | Right: " << root->right->data << endl;
    cout << "Height: " << height(root) << endl;
    cout << "Preorder: "; preorder(root); cout << endl << endl;
}

int main() {
    int increasing[] = {30, 35, 45};
    int decreasing[] = {13, 10, 5};
    testSequence(increasing, 3);
    testSequence(decreasing, 3);
    return 0;
}
