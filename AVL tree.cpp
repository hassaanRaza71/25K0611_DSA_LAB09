#include <iostream>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        height = 1;
        left = right = NULL;
    }
};

// HEIGHT
int height(Node* root) {
    if(root == NULL)
        return 0;

    return root->height;
}

// BALANCE FACTOR
int balanceFactor(Node* root) {
    if(root == NULL)
        return 0;

    return height(root->left) - height(root->right);
}

// RIGHT ROTATION (LL)
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    // Update heights manually
    int lh = height(y->left);
    int rh = height(y->right);
    y->height = 1 + (lh > rh ? lh : rh);

    lh = height(x->left);
    rh = height(x->right);
    x->height = 1 + (lh > rh ? lh : rh);

    return x;
}

// LEFT ROTATION (RR)
Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    // Update heights manually
    int lh = height(x->left);
    int rh = height(x->right);
    x->height = 1 + (lh > rh ? lh : rh);

    lh = height(y->left);
    rh = height(y->right);
    y->height = 1 + (lh > rh ? lh : rh);

    return y;
}

// INSERT
Node* insert(Node* root, int value) {

    if(root == NULL)
        return new Node(value);

    if(value < root->data)
        root->left = insert(root->left, value);

    else if(value > root->data)
        root->right = insert(root->right, value);

    else
        return root;

    // Update height
    int lh = height(root->left);
    int rh = height(root->right);
    root->height = 1 + (lh > rh ? lh : rh);

    // Calculate BF
    int bf = balanceFactor(root);

    // LL
    if(bf > 1 && value < root->left->data)
        return rightRotate(root);

    // RR
    if(bf < -1 && value > root->right->data)
        return leftRotate(root);

    // LR
    if(bf > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL
    if(bf < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// INORDER
void inorder(Node* root) {
    if(root == NULL)
        return;

    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;

    root = insert(root, 10);
    root = insert(root, 20);
    root = insert(root, 30);
    root = insert(root, 40);
    root = insert(root, 50);
    root = insert(root, 60);
    root = insert(root, 70);

    cout << "Inorder: ";
    inorder(root);

    cout << "\nRoot: " << root->data;
    cout << "\nHeight: " << height(root);
    cout << "\nBalance Factor: " << balanceFactor(root);

    return 0;
}
