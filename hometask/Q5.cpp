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

    if (balance > 1 && value < root->left->data) return rightRotate(root);
    if (balance < -1 && value > root->right->data) return leftRotate(root);
    if (balance > 1 && value > root->left->data) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && value < root->right->data) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

Node* minValueNode(Node* n) {
    Node* curr = n;
    while (curr->left != NULL) curr = curr->left;
    return curr;
}

Node* deleteNode(Node* root, int key) {
    if (root == NULL) return root;

    if (key < root->data) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->data) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == NULL || root->right == NULL) {
            Node* temp = (root->left != NULL) ? root->left : root->right;
            delete root;
            return temp;
        }
        Node* temp = minValueNode(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    updateHeight(root);
    int balance = getBalance(root);

    if (balance > 1 && getBalance(root->left) >= 0) {
        cout << "  LL case at " << root->data << " -> rightRotate" << endl;
        return rightRotate(root);
    }
    if (balance > 1 && getBalance(root->left) < 0) {
        cout << "  LR case at " << root->data << " -> leftRotate child, then rightRotate" << endl;
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) {
        cout << "  RR case at " << root->data << " -> leftRotate" << endl;
        return leftRotate(root);
    }
    if (balance < -1 && getBalance(root->right) > 0) {
        cout << "  RL case at " << root->data << " -> rightRotate child, then leftRotate" << endl;
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void runTest(string name, int values[], int n, int toDelete) {
    Node* root = NULL;
    for (int i = 0; i < n; i++) root = insert(root, values[i]);
    cout << name << endl;
    cout << "Before: "; preorder(root); cout << endl;
    cout << "Delete " << toDelete << endl;
    root = deleteNode(root, toDelete);
    cout << "After:  "; preorder(root);
    cout << "| root balance = " << getBalance(root) << endl << endl;
}

int main() {
    int ll[] = {30, 20, 40, 10};
    int rr[] = {20, 10, 30, 40};
    int lr[] = {30, 10, 40, 20};
    int rl[] = {20, 10, 30, 25};
    runTest("=== LL test ===", ll, 4, 40);
    runTest("=== RR test ===", rr, 4, 10);
    runTest("=== LR test ===", lr, 4, 40);
    runTest("=== RL test ===", rl, 4, 10);
    return 0;
}
